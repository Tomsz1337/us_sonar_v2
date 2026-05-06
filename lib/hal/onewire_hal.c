#include "onewire_hal.h"

static PIO pio;
static int offset;
static int sm;

int onewire_init(PIO pio_inst, uint pin)
{
    int err = 0;
    pio = pio_inst;
    float div = (float)clock_get_hz(clk_sys) / 1000000;
    offset = pio_add_program(pio, &onewire_program);
    sm = pio_claim_unused_sm(pio, true);
    pio_sm_config c = onewire_program_get_default_config(offset);
    sm_config_set_sideset_pins(&c, pin);
    sm_config_set_in_pins(&c, pin);
    pio_gpio_init(pio, pin);
    sm_config_set_clkdiv(&c, div);
    sm_config_set_out_shift(&c, true, true, 8); 
    sm_config_set_in_shift(&c, true, true, 8);  
    pio_sm_init(pio, sm, offset, &c);
    pio_sm_set_enabled(pio, sm, true);
    return err;
}

static inline void program_jmp(uint label_offset)
{
    pio_sm_exec(pio, sm, pio_encode_jmp(offset + label_offset));
}

bool onewire_reset()
{
    pio_sm_clear_fifos(pio, sm);
    program_jmp(onewire_offset_reset);
    uint32_t presence = pio_sm_get_blocking(pio, sm);
    return (presence == 0);
}

void onewire_write_byte(uint8_t byte)
{
    for(int i = 0; i<8; i++)
    {
        bool bit = (byte >> i) & 1;
        if(bit)
        {
            program_jmp(onewire_offset_write_1);
        }
        else
        {
            program_jmp(onewire_offset_write_0);
        }
        pio_sm_put_blocking(pio, sm, 0);
    }
}

uint8_t onewire_read_byte()
{
    uint8_t byte = 0;
    for(int i = 0; i<8; i++)
    {
        program_jmp(onewire_offset_read_bit);
        pio_sm_put_blocking(pio, sm, 0);
        if(pio_sm_get_blocking(pio, sm))
        {
            byte |= (1 << i);
        }
    }
}

uint8_t onewire_crc8(const uint8_t *data, size_t len) 
{
    uint8_t crc = 0;
    for (size_t i = 0; i < len; i++) 
    {
        uint8_t inbyte = data[i];
        for (uint8_t j = 0; j < 8; j++) 
        {
            uint8_t mix = (crc ^ inbyte) & 0x01;
            crc >>= 1;
            if (mix) {crc ^= 0x8C;}
            inbyte >>= 1;
        }
    }
    return crc;
}
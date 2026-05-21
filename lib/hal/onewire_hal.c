#include "onewire_hal.h"

#include "pico/stdlib.h"

static PIO pio;
static int offset;
static int sm;

int onewire_init(PIO pio_inst, uint pin) {
    pio = pio_inst;
    float div = (float)clock_get_hz(clk_sys) / 100000; 
    
    offset = pio_add_program(pio, &onewire_program);
    sm = pio_claim_unused_sm(pio, true);
    
    pio_sm_config c = onewire_program_get_default_config(offset);
    
    pio_gpio_init(pio, pin);
    gpio_pull_up(pin);
    
    pio_sm_set_pins_with_mask(pio, sm, 0, (1u << pin));
    pio_sm_set_pindirs_with_mask(pio, sm, 0, (1u << pin));
    
    sm_config_set_sideset_pins(&c, pin);
    sm_config_set_in_pins(&c, pin);
    sm_config_set_clkdiv(&c, div);
    
    sm_config_set_out_shift(&c, true, false, 8); 
    sm_config_set_in_shift(&c, true, false, 8);  

    pio_sm_init(pio, sm, offset, &c);
    pio_sm_set_enabled(pio, sm, true);
    return 0;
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
    sleep_us(200);
    return (presence == 0);
}

void onewire_write_byte(uint8_t byte) 
{
    pio_sm_clear_fifos(pio, sm);
    pio_sm_put_blocking(pio, sm, byte);
    program_jmp(onewire_offset_write_byte);
    while(!pio_sm_is_tx_fifo_empty(pio, sm)) 
    {
        tight_loop_contents();
    }
    sleep_us(200);
}

uint8_t onewire_read_byte() 
{
    uint8_t byte = 0;
    program_jmp(onewire_offset_read_bit);
    
   for(int i = 0; i < 8; i++) 
   {
        pio_sm_clear_fifos(pio, sm);
        program_jmp(onewire_offset_read_bit);
        uint32_t bit = pio_sm_get_blocking(pio, sm);
        if(bit & 0x01) 
        {
            byte |= (1 << i);
        }
    }
    return byte;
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
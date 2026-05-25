#include "onewire_hal.h"

#include "pico/stdlib.h"

static PIO pio;
static int offset;
static int sm;
static uint gpio_pin;

int onewire_init(PIO pio_inst, uint pin) {
    pio = pio_inst;
    gpio_pin = pin;
    float div = (float)clock_get_hz(clk_sys) / 500000; 
    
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
    sleep_us(850);
}

uint32_t onewire_read_byte() 
{
    program_jmp(onewire_offset_read_byte);
    return (pio_sm_get_blocking(pio, sm) >> 24);
}

uint32_t onewire_crc8(const uint32_t *data, size_t len) 
{
    uint32_t crc = 0;
    for (size_t i = 0; i < len; i++) 
    {
        uint32_t inbyte = data[i];
        for (uint32_t j = 0; j < 8; j++) 
        {
            uint32_t mix = (crc ^ inbyte) & 0x01;
            crc >>= 1;
            if (mix) {crc ^= 0x8C;}
            inbyte >>= 1;
        }
    }
    return crc;
}

onewire_diag_t onewire_get_diagnostics(void)
{
    onewire_diag_t diag = {0};

    if (pio == NULL)
    {
        return diag;
    }

    // 1. Check if the assigned state machine is running
    uint32_t enabled_mask = (1u << (PIO_CTRL_SM_ENABLE_LSB + sm));
    diag.pio_enabled = (pio->ctrl & enabled_mask) ? true : false;

    // 2. Check Pin Multiplexing (Function Select)
    uint32_t expected_mux = (pio == pio0) ? GPIO_FUNC_PIO0 : GPIO_FUNC_PIO1;
    diag.pin_mux_correct = (gpio_get_function(gpio_pin) == expected_mux) ? true : false;

    // 3. Electrical Sanity Check: OneWire requires an external pull-up resistor.
    diag.line_idle_high = gpio_get(gpio_pin);

    // 4. Get current Program Counter (PC)
    diag.program_counter = pio_sm_get_pc(pio, sm);

    return diag;
}
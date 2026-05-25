#include "pulse_gen.h"

void pulse_gen_program_init(pulse_gen_cfg_t *pg_cfg) 
{
    pg_cfg->pio = pio0;
    pg_cfg->sm = pio_claim_unused_sm(pg_cfg->pio, true);
    int offset = pio_add_program(pg_cfg->pio, &pulse_gen_program);
    float div = (float)clock_get_hz(clk_sys) / pg_cfg->freqHz / 4;
    pio_sm_config c = pulse_gen_program_get_default_config(offset);
    pio_gpio_init(pg_cfg->pio, pg_cfg->pin);
    sm_config_set_set_pins(&c, pg_cfg->pin, 1);
    pio_sm_set_consecutive_pindirs(pg_cfg->pio, pg_cfg->sm, pg_cfg->pin, 1, true);
    sm_config_set_clkdiv(&c, div);
    pio_sm_init(pg_cfg->pio, pg_cfg->sm, offset, &c);
}

void pulse_gen_start(pulse_gen_cfg_t *pg_cfg) 
{
    pio_sm_set_enabled(pg_cfg->pio, pg_cfg->sm, false);
    pio_sm_clear_fifos(pg_cfg->pio, pg_cfg->sm);
    pio_sm_restart(pg_cfg->pio, pg_cfg->sm);
    pio_sm_put_blocking(pg_cfg->pio, pg_cfg->sm, pg_cfg->nPulses - 1);
    pio_sm_set_enabled(pg_cfg->pio, pg_cfg->sm, true);
}

pulse_gen_diag_t pio_hal_get_diagnostics(const pulse_gen_cfg_t *pg_cfg)
{
    pulse_gen_diag_t diag = {0};

    if (pg_cfg == NULL || pg_cfg->pio == NULL)
    {
        return diag;
    }

    // 1. Check if the specific state machine is enabled
    uint32_t enabled_mask = (1u << (PIO_CTRL_SM_ENABLE_LSB + pg_cfg->sm));
    diag.is_enabled = (pg_cfg->pio->ctrl & enabled_mask) ? true : false;

    // 2. Check Pin Multiplexing (Function Select)
    uint32_t expected_mux = (pg_cfg->pio == pio0) ? GPIO_FUNC_PIO0 : GPIO_FUNC_PIO1;
    
    if (gpio_get_function(pg_cfg->pin) == expected_mux)
    {
        diag.pin_mux_correct = true;
    }
    else
    {
        diag.pin_mux_correct = false;
    }

    // 3. Read the Current Program Counter (PC) of the State Machine
    diag.program_counter = pio_sm_get_pc(pg_cfg->pio, pg_cfg->sm);

    // 4. Verify if the PIO clock sys peripheral is active
    diag.pio_clock_enabled = (pg_cfg->pio->sm[pg_cfg->sm].clkdiv != 0) ? true : false;

    return diag;
}
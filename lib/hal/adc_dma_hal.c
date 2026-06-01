#include "adc_dma_hal.h"
#include "hardware/gpio.h"
#include "hardware/structs/padsbank0.h"

static uint dma_chan;
static dma_channel_config dma_cfg;

void adc_dma_init()
{
    adc_init();
    adc_fifo_setup(true, true, 1, false, false);

    dma_chan = dma_claim_unused_channel(true);
    dma_cfg = dma_channel_get_default_config(dma_chan);
    channel_config_set_transfer_data_size(&dma_cfg, DMA_SIZE_16);
    channel_config_set_read_increment(&dma_cfg, false);
    channel_config_set_write_increment(&dma_cfg, true);
    channel_config_set_dreq(&dma_cfg, DREQ_ADC);
}

void adc_dma_apply_config(adc_dma_config_t *cfg)
{
    adc_run(false);
    adc_fifo_drain();
    adc_gpio_init(cfg->gpio_pin);
    adc_select_input(cfg->adc_channel);

    float clkdiv = (48000000.0f / cfg->sample_rate) - 1.0f;
    adc_set_clkdiv(clkdiv);
}

void adc_dma_start(uint16_t *buffer, size_t count)
{
    dma_channel_configure(dma_chan, &dma_cfg, buffer, &adc_hw->fifo, count, false);
    adc_run(true);
    dma_channel_start(dma_chan);
}

void adc_dma_wait(void)
{
    dma_channel_wait_for_finish_blocking(dma_chan);
    adc_run(false);
    adc_fifo_drain();
}

adc_dma_hal_diag_t adc_dma_hal_get_diagnostics(adc_dma_config_t *cfg)
{
    adc_dma_apply_config(cfg);
    cfg->dma_chan_cfg = dma_cfg;
    cfg->channel = dma_chan;
    adc_dma_hal_diag_t diag = {0};

    if (cfg == NULL)
    {
        return diag;
    }

    diag.adc_enabled = (adc_hw->cs & ADC_CS_EN_BITS) ? true : false;

    uint32_t pad_reg = pads_bank0_hw->io[cfg->gpio_pin];
    bool input_enabled = (pad_reg & PADS_BANK0_GPIO0_IE_BITS) ? true : false;
    bool has_pullup    = (pad_reg & PADS_BANK0_GPIO0_PUE_BITS) ? true : false;
    bool has_pulldown  = (pad_reg & PADS_BANK0_GPIO0_PDE_BITS) ? true : false;

    if (!input_enabled && !has_pullup && !has_pulldown)
    {
        diag.pin_analog_mode = true;
    }
    else
    {
        diag.pin_analog_mode = false;
    }

    if (cfg->channel >= 0 && cfg->channel < NUM_DMA_CHANNELS)
    {
        diag.dma_channel_valid = true;
        diag.dma_ctrl_status = dma_hw->ch[cfg->channel].ctrl_trig;
    }
    else
    {
        diag.dma_channel_valid = false;
    }

    return diag;
}
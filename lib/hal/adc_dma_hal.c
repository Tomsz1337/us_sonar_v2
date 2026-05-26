#include "adc_dma_hal.h"

static uint dma_chan;
static dma_channel_config dma_cfg;

void adc_dma_init(adc_dma_config_t *cfg)
{
    adc_init();
    adc_fifo_setup(true, true, 1, false, false);

    cfg->channel = dma_chan = dma_claim_unused_channel(true);
    cfg->dma_chan_cfg = dma_cfg = dma_channel_get_default_config(dma_chan);
    channel_config_set_transfer_data_size(&dma_cfg, DMA_SIZE_16);
    channel_config_set_read_increment(&dma_cfg, false);
    channel_config_set_write_increment(&dma_cfg, true);
    channel_config_set_dreq(&dma_cfg, DREQ_ADC);
}

void adc_dma_apply_config(const adc_dma_config_t *cfg)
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

adc_dma_hal_diag_t adc_dma_hal_get_diagnostics(const adc_dma_config_t *cfg)
{
    adc_dma_hal_diag_t diag = {0};

    if (cfg == NULL)
    {
        return diag;
    }

    // 1. Verify if the ADC peripheral is powered up and running (EN bit in CS register)
    diag.adc_enabled = (adc_hw->cs & ADC_CS_EN_BITS) ? true : false;

    // 2. Verify Pin Configuration for Analog Input
    if (gpio_get_function(cfg->gpio_pin) == GPIO_FUNC_NULL &&
        !gpio_is_pulled_up(cfg->gpio_pin) &&
        !gpio_is_pulled_down(cfg->gpio_pin))
    {
        diag.pin_analog_mode = true;
    }
    else
    {
        diag.pin_analog_mode = false;
    }

    // 3. Verify DMA Channel status
    if (cfg->channel >= 0 && cfg->channel < NUM_DMA_CHANNELS)
    {
        diag.dma_channel_valid = true;
        
        // Read the raw CTRL_TRIG register of this DMA channel to inspect flags (BUSY, AHB_ERROR, etc.)
        diag.dma_ctrl_status = dma_hw->ch[cfg->channel].ctrl_trig;
    }
    else
    {
        diag.dma_channel_valid = false;
    }

    return diag;
}
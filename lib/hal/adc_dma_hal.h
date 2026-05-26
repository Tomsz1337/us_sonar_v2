#pragma once

#include <stdint.h>
#include "hardware/adc.h"
#include "hardware/dma.h"

typedef struct {
    uint adc_channel;
    uint gpio_pin;
    float sample_rate;
    uint channel;
    dma_channel_config dma_chan_cfg
} adc_dma_config_t;

void adc_dma_init(adc_dma_config_t *cfg); 
void adc_dma_apply_config(const adc_dma_config_t *cfg);
void adc_dma_start(uint16_t *buffer, size_t count);
void adc_dma_wait(void);

typedef struct {
    bool adc_enabled;         ///< True if the ADC peripheral clock is active
    bool pin_analog_mode;     ///< True if GPIO pin is correctly set to pure analog input
    bool dma_channel_valid;   ///< True if the allocated DMA channel is configured and ready
    uint32_t dma_ctrl_status; ///< Raw control and status register (CTRL_TRIG) of the DMA channel
} adc_dma_hal_diag_t;

/** Retrieves configuration and hardware engine diagnostics for the ADC-DMA subsystem. */
adc_dma_hal_diag_t adc_dma_hal_get_diagnostics(const adc_dma_config_t *cfg);
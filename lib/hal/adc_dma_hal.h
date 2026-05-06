#pragma once

#include <stdint.h>
#include "hardware/adc.h"
#include "hardware/dma.h"

typedef struct {
    uint adc_channel;
    uint gpio_pin;
    float sample_rate;
} adc_dma_config_t;

void adc_dma_init(void); 
void adc_dma_apply_config(const adc_dma_config_t *cfg);
void adc_dma_start(uint16_t *buffer, size_t count);
void adc_dma_wait(void);
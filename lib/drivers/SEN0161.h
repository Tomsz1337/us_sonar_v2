#pragma once

#include "adc_dma_hal.h"
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    float v_offset;              
    float m_slope;               
    float voltage_divider_ratio; 
} sen0161_cfg_t;

float SEN0161_read(const sen0161_cfg_t *cfg, const uint16_t *buffer, size_t count);

#ifdef __cplusplus
}
#endif

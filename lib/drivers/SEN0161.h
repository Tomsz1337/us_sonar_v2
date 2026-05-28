#pragma once

#include "adc_dma_hal.h"
#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    float v_offset;              
    float m_slope;               
    float voltage_divider_ratio; 
} sen0161_cfg_t;

float SEN0161_read(const sen0161_cfg_t *cfg, const uint16_t *buffer, size_t count);

typedef struct 
{
    bool sensor_connected;   // True if voltage is within reasonable analog limits
    float raw_voltage;       // Measured voltage from ADC [V]
    float estimated_ph;      // Calculated pH based on current calibration
    bool adc_saturation_high;// True if ADC is maxed out (short to VCC)
    bool adc_saturation_low; // True if ADC is at zero (short to GND)
} SEN0161_Diag_t;

SEN0161_Diag_t SEN0161_GetDiagnostics(const adc_dma_config_t *cfg);

#ifdef __cplusplus
}
#endif

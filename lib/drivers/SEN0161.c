#include "SEN0161.h"

#define ADC_VREF        3.3f
#define ADC_MAX_VALUE   4095.0f
#define PH_7_VOLTAGE    1.65f     
#define PH_SLOPE        5.7f

float SEN0161_read(const sen0161_cfg_t *cfg, const uint16_t *buffer, size_t count) 
{
    if(count == 0) return 0.0f;

    uint32_t sum = 0;
    for (size_t i = 0; i < count; i++) 
    {
        sum += buffer[i];
    }

    float avg_raw = (float)sum / (float)count;
    float v_adc = (avg_raw * 3.3f) / 4095.0f;
    
    float v_sensor = v_adc * cfg->voltage_divider_ratio;

    float ph = 7.0f + (cfg->v_offset - v_sensor) * cfg->m_slope;

    if(ph < 0.0f) ph = 0.0f;
    if(ph > 14.0f) ph = 14.0f;

    return ph;
}

SEN0161_Diag_t SEN0161_GetDiagnostics(const adc_dma_config_t *cfg)
{
    SEN0161_Diag_t diag = {0};

    if (cfg == NULL)
    {
        return diag;
    }

    // 1. Select the correct ADC channel and perform a raw synchronous read
    adc_select_input(cfg->adc_channel);
    uint16_t raw_adc = adc_read();

    // 2. Convert raw digital value to actual physical voltage
    diag.raw_voltage = ((float)raw_adc * ADC_VREF) / ADC_MAX_VALUE;

    // 3. Calculate estimated pH value using standard linear regression formula:
    // pH = 7.0 + (V_neutral - V_actual) / Slope
    diag.estimated_ph = 7.0f + ((PH_7_VOLTAGE - diag.raw_voltage) / PH_SLOPE);

    // 4. Check for Electrical Saturation (Signal integrity boundaries)
    if (diag.raw_voltage < 0.05f) 
    {
        diag.adc_saturation_low = true;
        diag.sensor_connected = false;
    }
    else if (diag.raw_voltage > (ADC_VREF - 0.05f)) 
    {
        diag.adc_saturation_high = true;
        diag.sensor_connected = false;
    }
    else 
    {
        // Voltage is within safe operational limits
        diag.adc_saturation_low = false;
        diag.adc_saturation_high = false;
        diag.sensor_connected = true;
    }

    return diag;
}
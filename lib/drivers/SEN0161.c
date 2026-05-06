#include "SEN0161.h"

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
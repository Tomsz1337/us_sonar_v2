#pragma once

#include "i2c_hal.h"
#include <math.h>

#ifdef __cplusplus
extern "C" {
#endif

#define ALTITUDE 300
typedef struct {
    int16_t AC1;
    int16_t AC2;
    int16_t AC3;
    uint16_t AC4;
    uint16_t AC5;
    uint16_t AC6;
    int16_t B1;
    int16_t B2;
    int16_t MB;
    int16_t MC;
    int16_t MD;
} bmp085_calib_t;

bool bmp085_init(const I2C_config *cfg);
void bmp085_read_calibration(const I2C_config *cfg, uint8_t addr, bmp085_calib_t *calib);
float bmp085_get_pressure_hpa(const I2C_config *cfg, bmp085_calib_t *c, bool normalized);

#ifdef __cplusplus
}
#endif

#pragma once

#include "hardware/i2c.h"
#include <math.h>

#ifdef __cplusplus
extern "C" {
#endif

#define ALTITUDE 180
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

bool bmp085_init(i2c_inst_t *i2c);
void bmp085_read_calibration(i2c_inst_t *i2c, uint8_t addr, bmp085_calib_t *calib);
float bmp085_get_pressure_hpa(i2c_inst_t *i2c, bmp085_calib_t *c, bool normalized);

#ifdef __cplusplus
}
#endif

#pragma once

#include "i2c_hal.h"
#include <math.h>

#ifdef __cplusplus
extern "C" {
#endif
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

static float altitude;

bool bmp085_init(const i2c_config_t *cfg);
void bmp085_read_calibration(const i2c_config_t *cfg, uint8_t addr, bmp085_calib_t *calib);
float bmp085_get_pressure_hpa(const i2c_config_t *cfg, bmp085_calib_t *c, bool normalized);
float bmp085_get_altitude(float alt);

typedef struct {
    bool i2c_ack_ok;          ///< True if the sensor acknowledges I2C and returns ID 0x55
    bool calib_data_valid;    ///< True if calibration coefficients are not zero or saturated
    uint8_t chip_id;          ///< Raw chip ID read from register 0xD0 (Expected: 0x55)
} bmp085_diag_t;

/** Retrieves physical validation and integrity markers from the BMP085 sensor. */
bmp085_diag_t bmp085_get_diagnostics(const i2c_config_t *cfg, const bmp085_calib_t *c);

#ifdef __cplusplus
}
#endif

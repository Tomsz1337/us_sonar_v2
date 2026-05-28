#pragma once

#include "i2c_hal.h"
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

float hdc2080_read_humidity(const i2c_config_t *cfg);
float hdc2080_read_temperature(const i2c_config_t *cfg);

typedef struct {
    bool i2c_ack_ok;          ///< True if the sensor acknowledges its I2C address
    bool device_id_match;     ///< True if Manufacturer and Device IDs match TI factory values
    uint16_t manufacturer_id; ///< Raw manufacturer ID read from registers 0xFC-0xFD
    uint16_t device_id;       ///< Raw device ID read from registers 0xFE-0xFF
} hdc2080_diag_t;

/** Retrieves physical chip validation parameters from the HDC2080 sensor via I2C. */
hdc2080_diag_t hdc2080_get_diagnostics(const i2c_config_t *cfg);

#ifdef __cplusplus
}
#endif

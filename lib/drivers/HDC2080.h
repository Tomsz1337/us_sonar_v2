#pragma once

#include "i2c_hal.h"
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

float hdc2080_read_humidity(const I2C_config *cfg);
float hdc2080_read_temperature(const I2C_config *cfg);

#ifdef __cplusplus
}
#endif

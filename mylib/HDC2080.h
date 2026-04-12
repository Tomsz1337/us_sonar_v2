#pragma once

#include "hardware/i2c.h"

#ifdef __cplusplus
extern "C" {
#endif

float hdc2080_read_humidity(i2c_inst_t *i2c);
float hdc2080_read_temperature(i2c_inst_t *i2c);

#ifdef __cplusplus
}
#endif

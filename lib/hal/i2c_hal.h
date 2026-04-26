#pragma once

#include <stdint.h>
#include "hardware/i2c.h"
#include "hardware/gpio.h"

#ifdef __cplusplus
extern "C" {
#endif

#define I2C_TIMEOUT_US 3000

typedef struct {
    i2c_inst_t *i2c;
    uint baudrate;
    uint sda_pin;
    uint scl_pin;
} I2C_config;

uint i2c_init_HAL(const I2C_config *cfg);
int i2c_read_HAL(const I2C_config *cfg, uint8_t addr, uint8_t *dst, size_t len, bool nostop);
int i2c_write_HAL(const I2C_config *cfg, uint8_t addr, const uint8_t *src, size_t len, bool nostop);

#ifdef __cplusplus
}
#endif
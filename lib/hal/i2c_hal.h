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
}i2c_config_t;

uint i2c_init_HAL(const i2c_config_t *cfg);
int i2c_read_HAL(const i2c_config_t *cfg, uint8_t addr, uint8_t *dst, size_t len, bool nostop);
int i2c_write_HAL(const i2c_config_t *cfg, uint8_t addr, const uint8_t *src, size_t len, bool nostop);

typedef struct {
    bool is_enabled;          ///< True if the I2C peripheral is active in hardware
    bool pins_mux_correct;    ///< True if both SDA and SCL pins are mapped to GPIO_FUNC_I2C
    bool sda_idle_high;       ///< True if SDA line is HIGH at idle (verifies pull-up)
    bool scl_idle_high;       ///< True if SCL line is HIGH at idle (verifies pull-up)
    uint32_t actual_baudrate; ///< Read back the real operating speed from clock registers
} i2c_hal_diag_t;

/** Retrieves physical and configuration diagnostics for the specified I2C instance. */
i2c_hal_diag_t i2c_hal_get_diagnostics(const i2c_config_t *cfg);

#ifdef __cplusplus
}
#endif
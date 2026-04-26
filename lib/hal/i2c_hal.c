#include "i2c_hal.h"

uint i2c_init_HAL(const I2C_config *cfg)
{
    uint b = i2c_init(cfg->i2c, cfg->baudrate);

    gpio_set_function(cfg->sda_pin, GPIO_FUNC_I2C);
    gpio_set_function(cfg->scl_pin, GPIO_FUNC_I2C);

    gpio_pull_up(cfg->sda_pin);
    gpio_pull_up(cfg->scl_pin);
    return b;
}

int i2c_read_HAL(const I2C_config *cfg, uint8_t addr, uint8_t *dst, size_t len, bool nostop)
{
    return i2c_read_blocking_until(cfg->i2c, addr, dst, len, nostop, make_timeout_time_us(I2C_TIMEOUT_US));
}

int i2c_write_HAL(const I2C_config *cfg, uint8_t addr, const uint8_t *src, size_t len, bool nostop)
{
    return i2c_write_blocking_until(cfg->i2c, addr, src, len, nostop, make_timeout_time_us(I2C_TIMEOUT_US));
}

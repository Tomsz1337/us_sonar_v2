#include "i2c_hal.h"

static uint baudrate;

uint i2c_init_HAL(const i2c_config_t *cfg)
{
    uint b = i2c_init(cfg->i2c, cfg->baudrate);
    baudrate = b;
    gpio_set_function(cfg->sda_pin, GPIO_FUNC_I2C);
    gpio_set_function(cfg->scl_pin, GPIO_FUNC_I2C);

    gpio_pull_up(cfg->sda_pin);
    gpio_pull_up(cfg->scl_pin);
    return b;
}

int i2c_read_HAL(const i2c_config_t *cfg, uint8_t addr, uint8_t *dst, size_t len, bool nostop)
{
    return i2c_read_blocking_until(cfg->i2c, addr, dst, len, nostop, make_timeout_time_us(I2C_TIMEOUT_US));
}

int i2c_write_HAL(const i2c_config_t *cfg, uint8_t addr, const uint8_t *src, size_t len, bool nostop)
{
    return i2c_write_blocking_until(cfg->i2c, addr, src, len, nostop, make_timeout_time_us(I2C_TIMEOUT_US));
}

i2c_hal_diag_t i2c_hal_get_diagnostics(const i2c_config_t *cfg)
{
    i2c_hal_diag_t diag = {0};

    if (cfg == NULL || cfg->i2c == NULL)
    {
        return diag;
    }

    // 1. Verify if the I2C block is enabled (ENABLE bit in IC_ENABLE register)
    diag.is_enabled = (i2c_get_hw(cfg->i2c)->enable & I2C_IC_ENABLE_ENABLE_BITS) ? true : false;

    // 2. Verify Pin Multiplexing (Function Select)
    if (gpio_get_function(cfg->sda_pin) == GPIO_FUNC_I2C &&
        gpio_get_function(cfg->scl_pin) == GPIO_FUNC_I2C)
    {
        diag.pins_mux_correct = true;
    }
    else
    {
        diag.pins_mux_correct = false;
    }

    // 3. Electrical Check
    diag.sda_idle_high = gpio_get(cfg->sda_pin);
    diag.scl_idle_high = gpio_get(cfg->scl_pin);

    // 4. Get the real speed calculated by the hardware clock architecture
    diag.actual_baudrate = baudrate;

    return diag;
}
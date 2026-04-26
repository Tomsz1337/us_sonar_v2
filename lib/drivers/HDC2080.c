#include "HDC2080.h"
#include <stdio.h>
#define HDC2080_ADDR 0x40

float hdc2080_read_humidity(const I2C_config *cfg)
{
    uint8_t data[2];
    uint8_t buf[2] = {0x0F, 0x01}; 

    i2c_write_HAL(cfg, HDC2080_ADDR, buf, 2, false);
    sleep_ms(20);

    uint8_t reg = 0x02;
    i2c_write_HAL(cfg, HDC2080_ADDR, &reg, 1, true);
    i2c_read_HAL(cfg, HDC2080_ADDR, data, 2, false);

    uint16_t raw = data[0] | (data[1] << 8);
    return ((float)raw / 65536.0f) * 100.0f;
}

float hdc2080_read_temperature(const I2C_config *cfg)
{
    uint8_t data[2];
    uint8_t buf[2] = {0x0F, 0x01}; 
    i2c_write_HAL(cfg, HDC2080_ADDR, buf, 2, false);
    sleep_ms(20);

    uint8_t reg = 0x00;
    i2c_write_HAL(cfg, HDC2080_ADDR, &reg, 1, true);
    i2c_read_HAL(cfg, HDC2080_ADDR, data, 2, false);

    uint16_t raw = data[0] | (data[1] << 8);
    return ((float)raw / 65536.0f) * 165.0f - 40.0f;
}

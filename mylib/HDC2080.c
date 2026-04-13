#include "HDC2080.h"
#include <stdio.h>
float hdc2080_read_humidity(i2c_inst_t *i2c)
{
    uint8_t data[2];
    uint8_t buf[2] = {0x0F, 0x01}; 

    i2c_write_blocking(i2c, 0x40, buf, 2, false);
    sleep_ms(20);

    uint8_t reg = 0x02;
    i2c_write_blocking(i2c, 0x40, &reg, 1, true);
    i2c_read_blocking(i2c, 0x40, data, 2, false);

    uint16_t raw = data[0] | (data[1] << 8);
    return ((float)raw / 65536.0f) * 100.0f;
}

float hdc2080_read_temperature(i2c_inst_t *i2c)
{
    uint8_t data[2];
    uint8_t buf[2] = {0x0F, 0x01}; 
    i2c_write_blocking(i2c, 0x40, buf, 2, false);
    sleep_ms(20);

    uint8_t reg = 0x00;
    i2c_write_blocking(i2c, 0x40, &reg, 1, true);
    i2c_read_blocking(i2c, 0x40, data, 2, false);

    uint16_t raw = data[0] | (data[1] << 8);
    return ((float)raw / 65536.0f) * 165.0f - 40.0f;
}

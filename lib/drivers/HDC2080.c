#include "HDC2080.h"
#include <stdio.h>

#define HDC2080_ADDR                    0x40
#define HDC2080_REG_MANUFACTURER_ID_L   0xFC
#define HDC2080_REG_DEVICE_ID_L         0xFE

float hdc2080_read_humidity(const i2c_config_t *cfg)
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

float hdc2080_read_temperature(const i2c_config_t *cfg)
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

hdc2080_diag_t hdc2080_get_diagnostics(const i2c_config_t *cfg)
{
    hdc2080_diag_t diag = {0};

    if (cfg == NULL)
    {
        return diag;
    }

    uint8_t id_reg_m = HDC2080_REG_MANUFACTURER_ID_L;
    uint8_t id_reg_d = HDC2080_REG_DEVICE_ID_L;
    uint8_t buffer[2] = {0};

    // 1. Read Manufacturer ID (2 bytes from 0xFC)
    int res1 = i2c_write_HAL(cfg, HDC2080_ADDR, &id_reg_m, 1, true);
    int res2 = i2c_read_HAL(cfg, HDC2080_ADDR, buffer, 2, false);

    if (res1 < 0 || res2 < 0)
    {
        diag.i2c_ack_ok = false;
        return diag;
    }
    
    diag.i2c_ack_ok = true;
    diag.manufacturer_id = buffer[0] | (buffer[1] << 8);

    // 2. Read Device ID (2 bytes from 0xFE)
    i2c_write_HAL(cfg, HDC2080_ADDR, &id_reg_d, 1, true);
    i2c_read_HAL(cfg, HDC2080_ADDR, buffer, 2, false);
    diag.device_id = buffer[0] | (buffer[1] << 8);

    // 3. Verify values with Texas Instruments factory defaults
    // Expected Manufacturer ID: 0x5449 ("TI")
    // Expected Device ID:       0x07D0
    if (diag.manufacturer_id == 0x5449 && diag.device_id == 0x07D0)
    {
        diag.device_id_match = true;
    }
    else
    {
        diag.device_id_match = false;
    }

    return diag;
}
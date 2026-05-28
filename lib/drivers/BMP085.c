#include "BMP085.h"

#define BMP085_ADDR 0x77

uint16_t bmp085_read_raw_temp(const i2c_config_t *cfg)
{
    uint8_t buf[2];
    buf[0] = 0xF4;
    buf[1] = 0x2E;
    uint8_t data[2];
    i2c_write_HAL(cfg, BMP085_ADDR, buf, 2, false);
    sleep_ms(20);

    uint8_t reg = 0xF6;
    i2c_write_HAL(cfg, BMP085_ADDR, &reg, 1, true);
    i2c_read_HAL(cfg, BMP085_ADDR, data, 2, false);
    
    return ((uint16_t)data[0] << 8) | data[1];
}

uint32_t bmp085_read_raw_pressure(const i2c_config_t *cfg)
{
    uint8_t buf[2];
    buf[0] = 0xF4;
    buf[1] = 0x34;
    uint8_t data[3];

    i2c_write_HAL(cfg, BMP085_ADDR, buf, 2, false);
    sleep_ms(20);

    uint8_t reg = 0xF6;
    i2c_write_HAL(cfg, BMP085_ADDR, &reg, 1, true);
    i2c_read_HAL(cfg, BMP085_ADDR, data, 3, false);

    return (((uint32_t)data[0] << 16 | (uint32_t)data[1] << 8 | data[2]) >> 8);
}

static int16_t bmp085_read_int16(const i2c_config_t *cfg, uint8_t addr, uint8_t reg)
{
    uint8_t buf[2];

    i2c_write_HAL(cfg, BMP085_ADDR, &reg, 1, true);
    i2c_read_HAL(cfg, BMP085_ADDR, buf, 2, false);

    return (int16_t)((buf[0] << 8) | buf[1]);
}

static uint16_t bmp085_read_uint16(const i2c_config_t *cfg, uint8_t addr, uint8_t reg)
{
    uint8_t buf[2];

    i2c_write_HAL(cfg, BMP085_ADDR, &reg, 1, true);
    i2c_read_HAL(cfg, BMP085_ADDR, buf, 2, false);

    return (uint16_t)((buf[0] << 8) | buf[1]);
}

void bmp085_read_calibration(const i2c_config_t *cfg, uint8_t addr, bmp085_calib_t *calib)
{
    calib->AC1 = bmp085_read_int16(cfg, addr, 0xAA);
    calib->AC2 = bmp085_read_int16(cfg, addr, 0xAC);
    calib->AC3 = bmp085_read_int16(cfg, addr, 0xAE);

    calib->AC4 = bmp085_read_uint16(cfg, addr, 0xB0);
    calib->AC5 = bmp085_read_uint16(cfg, addr, 0xB2);
    calib->AC6 = bmp085_read_uint16(cfg, addr, 0xB4);

    calib->B1  = bmp085_read_int16(cfg, addr, 0xB6);
    calib->B2  = bmp085_read_int16(cfg, addr, 0xB8);
    calib->MB  = bmp085_read_int16(cfg, addr, 0xBA);
    calib->MC  = bmp085_read_int16(cfg, addr, 0xBC);
    calib->MD  = bmp085_read_int16(cfg, addr, 0xBE);
}

bool bmp085_init(const i2c_config_t *cfg)
{
    uint8_t id_reg = 0xD0;
    uint8_t id;

    i2c_write_HAL(cfg, 0x77, &id_reg, 1, true);
    i2c_read_HAL(cfg, 0x77, &id, 1, false);

    return (id == 0x55);
}

int32_t bmp085_calc_B5(bmp085_calib_t *c, uint16_t UT)
{
    int32_t X1 = ((UT - c->AC6) * c->AC5) >> 15;
    int32_t X2 = ((int32_t)c->MC << 11) / (X1 + c->MD);
    return X1 + X2;
}

int32_t bmp085_pressure(bmp085_calib_t *c, uint16_t UT, uint32_t UP)
{
    int32_t B5 = bmp085_calc_B5(c, UT);
    int32_t B6 = B5 - 4000;

    int32_t X1 = (c->B2 * ((B6 * B6) >> 12)) >> 11;
    int32_t X2 = (c->AC2 * B6) >> 11;
    int32_t X3 = X1 + X2;

    int32_t B3 = (((c->AC1 * 4 + X3) << 0) + 2) >> 2;

    X1 = (c->AC3 * B6) >> 13;
    X2 = (c->B1 * ((B6 * B6) >> 12)) >> 16;
    X3 = ((X1 + X2) + 2) >> 2;

    uint32_t B4 = (c->AC4 * (uint32_t)(X3 + 32768)) >> 15;
    uint32_t B7 = ((uint32_t)UP - B3) * 50000;

    int32_t p;
    if (B7 < 0x80000000)
        p = (B7 << 1) / B4;
    else
        p = (B7 / B4) << 1;

    X1 = (p >> 8) * (p >> 8);
    X1 = (X1 * 3038) >> 16;
    X2 = (-7357 * p) >> 16;


    return p + ((X1 + X2 + 3791) >> 4);
}

float bmp085_get_pressure_hpa(const i2c_config_t *cfg, bmp085_calib_t *c, bool normalized)
{
    uint16_t UT = bmp085_read_raw_temp(cfg);
    sleep_ms(5);
    uint32_t UP = bmp085_read_raw_pressure(cfg);

    int32_t p = bmp085_pressure(c, UT, UP);
    if(normalized){return (p / 100.0f) * powf(1.0f - (altitude / 44330.0f), -5.255f);}
    return p / 100.0f;
}

float bmp085_get_altitude(float alt)
{
    altitude = alt;
}

bmp085_diag_t bmp085_get_diagnostics(const i2c_config_t *cfg, const bmp085_calib_t *c)
{
    bmp085_diag_t diag = {0};

    if (cfg == NULL || c == NULL)
    {
        return diag;
    }

    uint8_t id_reg = 0xD0;
    uint8_t id = 0;

    // 1. Read Chip ID register to confirm basic I2C communication
    int res1 = i2c_write_HAL(cfg, BMP085_ADDR, &id_reg, 1, true);
    int res2 = i2c_read_HAL(cfg, BMP085_ADDR, &id, 1, false);

    diag.chip_id = id;

    if (res1 < 0 || res2 < 0 || id != 0x55)
    {
        diag.i2c_ack_ok = false;
        diag.calib_data_valid = false;
        return diag;
    }

    diag.i2c_ack_ok = true;

    // 2. Validate calibration coefficients integrity
    // Saturated (0x0000 or 0xFFFF) coefficients mean communication/EEPROM failure
    if (c->AC1 == 0 || c->AC1 == -1 ||
        c->AC4 == 0 || c->AC4 == 0xFFFF ||
        c->AC6 == 0 || c->AC6 == 0xFFFF)
    {
        diag.calib_data_valid = false;
    }
    else
    {
        diag.calib_data_valid = true;
    }

    return diag;
}
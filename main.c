#include <stdio.h>
#include <stdint.h>

#include "pico/stdlib.h"
#include "pico/cyw43_arch.h"

#include "wifi_hal.h"
#include "adc_dma_hal.h"
#include "i2c_hal.h"
#include "spi_hal.h"

#include "TUSS4470.h"
#include "BMP085.h"
#include "HDC2080.h"

#include "comm.h"

#define NUM_SAMPLES 1000

typedef enum {IDLE, SENSOR, US} state_t;

static state_t device_state = IDLE;
static uint16_t captureBuffer[NUM_SAMPLES];
static uint16_t sensor_data[3];

static volatile cmd_id_t cmd = CMD_NONE;

int main() 
{
    stdio_init_all(); 
    
    wifi_init_ap();
    comm_init();

     // ===== HAL CONFIG =====
    I2C_config i2c_cfg = {
        .i2c = i2c0,
        .baudrate = 100000,
        .sda_pin = 4,
        .scl_pin = 5
    };
    i2c_init_HAL(&i2c_cfg);

    adc_dma_config_t adc_cfg = {
        .adc_channel = 0,
        .gpio_pin = 26,
        .sample_rate = 50000
    };
    adc_dma_init(&adc_cfg);

    // ===== DRIVERS =====
    bmp085_calib_t bmp;
    bmp085_init(&i2c_cfg);
    bmp085_read_calibration(&i2c_cfg, 0x77, &bmp);

    TUSS4470_settings sSettings;
    uint8_t tx_buff[2] = {0};

    sSettings.TUSS4470_SPI_Config.baud_rate = 500000;
    sSettings.TUSS4470_SPI_Config.cpha = 1;
    sSettings.TUSS4470_SPI_Config.cpol = 0;
    sSettings.TUSS4470_SPI_Config.csbf = 0;
    sSettings.TUSS4470_SPI_Config.data_bits = 8;
    sSettings.TUSS4470_SPI_Config.spi = spi0;

    sSettings.burstPin = 18;
    sSettings.nPulses = 16;

    sSettings.VDRV_CTRL = 0x0F;  
    sSettings.BPF_CONFIG_1 = 0x1D;
    sSettings.freqHz = 200000;
    sSettings.DEV_CTRL_2 = 0x00;
    sSettings.BURST_PULSE = 0x10;
    sSettings.ECHO_INT_CONFIG = 0x19;

    TUSS4470_init(&sSettings, tx_buff);
    
    while(1) 
    {  
        cyw43_arch_poll(); 

        switch(device_state)
        {
            case IDLE:
                if(cmd == CMD_RDY)
                {
                    device_state = SENSOR;
                    cmd = CMD_NONE;
                }
                break;
            case SENSOR:
                sensor_data[0] = (uint16_t)(bmp085_get_pressure_hpa(&i2c_cfg, &bmp, true) * 10);
                sensor_data[1] = (uint16_t)(hdc2080_read_temperature(&i2c_cfg) * 10);
                sensor_data[2] = (uint16_t)(hdc2080_read_humidity(&i2c_cfg) * 10);
                comm_send_sensor(sensor_data, 3);
                device_state = US;
                break; 
            case US:
                if(cmd == CMD_SENSOR)
                {
                    cmd = CMD_NONE;
                    device_state = SENSOR;
                    break;
                }
                if(cmd == CMD_STOP)
                {
                    cmd = CMD_NONE;
                    device_state = IDLE;
                    break;
                }
                
                adc_dma_start(captureBuffer, NUM_SAMPLES);
                TUSS4470_trigger(&sSettings, tx_buff);
                adc_dma_wait();
                comm_send_sonar(captureBuffer, NUM_SAMPLES);
                break;
            default:
                break;
        } 
        sleep_us(500);
    }
}


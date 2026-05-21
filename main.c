#include <stdio.h>
#include <stdint.h>

#include "pico/stdlib.h"
#include "pico/cyw43_arch.h"

#include "adc_dma_hal.h"
#include "i2c_hal.h"
#include "spi_hal.h"
#include "uart_hal.h"
#include "onewire_hal.h"

#include "TUSS4470.h"
#include "BMP085.h"
#include "HDC2080.h"
#include "DS18B20.h"
#include "SEN0161.h"
#include "NEO6M.h"

#include "comm.h"

#define NUM_SAMPLES 1000

static uint16_t captureBuffer[NUM_SAMPLES];
static uint16_t phBuffer[200];
static uint16_t sensor_data[5];
static uint16_t gps_data[3];

bool sonar_stream_enabled = false;
volatile cmd_id_t cmd = CMD_NONE;

int main() 
{
    stdio_init_all(); 
    // comm_init();
    
    //  // ===== HAL CONFIG =====
    // I2C_config i2c_cfg = {
    //     .i2c = i2c0,
    //     .baudrate = 100000,
    //     .sda_pin = 0,
    //     .scl_pin = 1
    // };
    // i2c_init_HAL(&i2c_cfg);

    // adc_dma_config_t adc_cfg_us = {
    //     .adc_channel = 0,
    //     .gpio_pin = 26,
    //     .sample_rate = 50000
    // };
    // adc_dma_config_t adc_cfg_ph = {
    //     .adc_channel = 2,
    //     .gpio_pin = 28,
    //     .sample_rate = 1000
    // };
    // adc_dma_init();

    // uart_config_t uart_cfg = {
    //     .inst = uart1,
    //     .tx_pin = 8,
    //     .rx_pin = 9,
    //     .baud_rate = 9600
    // };
    // uart_hal_init(&uart_cfg);

    onewire_init(pio1,15);
    // // ===== DRIVERS =====
    // gps_driver_init(uart_cfg.inst);
    // gps_data[0] = (uint16_t)(gps_get_latitude() * 10);
    // gps_data[1] = (uint16_t)(gps_get_longitude() * 10);
    // gps_data[2] = (uint16_t)(gps_get_altitude() * 10);

    // bmp085_calib_t bmp;
    // bmp085_init(&i2c_cfg);
    // bmp085_read_calibration(&i2c_cfg, 0x77, &bmp);
    // bmp085_get_altitude(gps_get_altitude());

    // sen0161_cfg_t ph_cfg = {
    //     .v_offset = 2.5f,
    //     .m_slope = 3.5f,
    //     .voltage_divider_ratio = 1.0f
    // };

    // TUSS4470_settings sSettings;
    // uint8_t tx_buff[2] = {0};

    // sSettings.TUSS4470_SPI_Config.baud_rate = 500000;
    // sSettings.TUSS4470_SPI_Config.cpha = 1;
    // sSettings.TUSS4470_SPI_Config.cpol = 0;
    // sSettings.TUSS4470_SPI_Config.csbf = 0;
    // sSettings.TUSS4470_SPI_Config.data_bits = 8;
    // sSettings.TUSS4470_SPI_Config.spi = spi0;

    // sSettings.burstPin = 18;
    // sSettings.nPulses = 16;

    // sSettings.VDRV_CTRL = 0x0F;  
    // sSettings.BPF_CONFIG_1 = 0x1D;
    // sSettings.freqHz = 200000;
    // sSettings.DEV_CTRL_2 = 0x00;
    // sSettings.BURST_PULSE = 0x10;
    // sSettings.ECHO_INT_CONFIG = 0x19;

    // TUSS4470_init(&sSettings, tx_buff);
    bool err = 0;
    float data = 0;
    while(1)
    {   
        //onewire_reset();
        //data = ds18b20_read_temp();
        onewire_reset();
        onewire_write_byte(0xCC);
        onewire_write_byte(0x44);
        //sleep_ms(750);
       // onewire_reset();
       // onewire_write_byte(0xCC);
       // onewire_write_byte(0xBE);
        sleep_ms(100);




        // cyw43_arch_poll();
    
        // if(cmd != CMD_NONE)
        // {
        //     switch(cmd)
        //     {
        //         case CMD_RDY:
        //             comm_send_ack(CMD_RDY);
        //             comm_send_gps(gps_data, 3);
        //             break;

        //         case CMD_SENSOR:
        //         {
        //             comm_send_ack(CMD_SENSOR);
        //             sensor_data[0] = (uint16_t)(bmp085_get_pressure_hpa(&i2c_cfg, &bmp, true) * 10);
        //             sensor_data[1] = (uint16_t)(hdc2080_read_temperature(&i2c_cfg) * 10);
        //             sensor_data[2] = (uint16_t)(hdc2080_read_humidity(&i2c_cfg) * 10);
        //             adc_dma_apply_config(&adc_cfg_ph);
        //             adc_dma_start(phBuffer, 200);
        //             adc_dma_wait();
        //             sensor_data[3] = (uint16_t)(SEN0161_read(&ph_cfg, phBuffer, 200) * 10);
        //             sensor_data[4] = 15;
        //             comm_send_sensor(sensor_data, 5);
        //             adc_dma_apply_config(&adc_cfg_us);
        //             break;
        //         }

        //         case CMD_US:
        //             comm_send_ack(CMD_US);
        //             adc_dma_apply_config(&adc_cfg_us);
        //             sonar_stream_enabled = true;
        //             break;

        //         case CMD_STOP:
        //             comm_send_ack(CMD_STOP);
        //             sonar_stream_enabled = false;
        //             break;
        //     }
        //     cmd = CMD_NONE;
        // }

        // if(sonar_stream_enabled)
        // {
        //     adc_dma_start(captureBuffer, NUM_SAMPLES);
        //     TUSS4470_trigger(&sSettings, tx_buff);
        //     adc_dma_wait();

        //     comm_send_sonar(captureBuffer, NUM_SAMPLES);

        //     sleep_ms(20);
        // }
        // else
        // {
        //     sleep_ms(5);
        // }
    }
}


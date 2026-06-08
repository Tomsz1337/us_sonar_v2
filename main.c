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
//#ifdef ENABLE_BITE
#include "bite.h"
//#endif

#define NUM_SAMPLES 1000

static uint16_t captureBuffer[NUM_SAMPLES];
static uint16_t phBuffer[200];
static uint16_t sensor_data[5];
static uint16_t gps_data[3];
static uint8_t tx_buff[2] = {0};
static bool sonar_stream_enabled = false;
volatile cmd_id_t cmd = CMD_NONE;

i2c_config_t i2c_cfg = {
        .i2c = i2c0,
        .baudrate = 100000,
        .sda_pin = 0,
        .scl_pin = 1
    };
adc_dma_config_t adc_cfg_us = {
        .adc_channel = 0,
        .gpio_pin = 26,
        .sample_rate = 50000
    };
adc_dma_config_t adc_cfg_ph = {
    .adc_channel = 2,
    .gpio_pin = 28,
    .sample_rate = 1000
};
uart_config_t uart_cfg = {
        .inst = uart0,
        .tx_pin = 12,
        .rx_pin = 13,
        .baud_rate = 9600
    };
spi_config_t spi_cfg = {
        .sck_pin = 18,
        .miso_pin = 16,
        .mosi_pin = 19,
        .csn_pin = 17,
        .baud_rate = 500000,
        .cpha = 1,
        .cpol = 0,
        .csbf = 0,
        .data_bits = 8,
        .spi = spi0
    };
pulse_gen_cfg_t pg_cfg = {
    .pin = 21,
    .sm = 0,
    .freqHz = 200000,
    .pio = pio0,
    .nPulses = 16
};
bmp085_calib_t bmp;
sen0161_cfg_t ph_cfg = {
        .v_offset = 2.5f,
        .m_slope = 3.5f,
        .voltage_divider_ratio = 1.0f
    };
TUSS4470_config TUSS4470;

int main() 
{
    stdio_init_all(); 
    comm_init();
    
    // ===== HAL CONFIG =====
    
    i2c_init_HAL(&i2c_cfg);
    adc_dma_init(&adc_cfg_us);
    uart_hal_init(&uart_cfg);
    onewire_init(pio1,10);
    spi_hal_init(&spi_cfg);

    // ===== DRIVERS =====
    gps_driver_init(uart_cfg.inst);
    gps_data[0] = (uint16_t)(gps_get_latitude() * 10);
    gps_data[1] = (uint16_t)(gps_get_longitude() * 10);
    gps_data[2] = (uint16_t)(gps_get_altitude() * 10);
    bmp085_init(&i2c_cfg);
    bmp085_read_calibration(&i2c_cfg, 0x77, &bmp);
    bmp085_get_altitude(gps_get_altitude());
    TUSS4470.TUSS4470_spi_config = &spi_cfg;
    TUSS4470.pg_cfg = &pg_cfg;
    TUSS4470.VDRV_CTRL = 0x01;  
    TUSS4470.BPF_CONFIG_1 = 0x1D;  
    TUSS4470.DEV_CTRL_2 = 0x00;
    TUSS4470.BURST_PULSE = 0x10;
    TUSS4470.ECHO_INT_CONFIG = 0x19;
    sleep_ms(2000);
    TUSS4470_init(&TUSS4470, tx_buff);

    if (!BITE_Self_Test_Run())
    {
        while (1) 
        {
            tight_loop_contents();
        }
    }
    printf("Application started successfully. Entering main loop...\n");
    while(cmd != CMD_RDY)
    {
        cyw43_arch_poll();
        //comm_send_rdy();
        sleep_ms(1);
    }
    comm_send_ack(CMD_RDY);
    comm_send_gps(gps_data, 3);
    cmd = CMD_NONE;
    uint8_t buff[2];

    while(1)
    {   
	// TUSS4470_read(&TUSS4470, 0x1D, buff);
    // //TUSS4470_write(&TUSS4470, 0x10, 0xcc, tx_buff);
    // //spi_write_blocking(spi0, buff, 2);
    // sleep_ms(500);
        cyw43_arch_poll();
    
        if(cmd != CMD_NONE)
        {
            switch(cmd)
            {
                case CMD_SENSOR:
                {
                    comm_send_ack(CMD_SENSOR);
                    sensor_data[0] = (uint16_t)(bmp085_get_pressure_hpa(&i2c_cfg, &bmp, true) * 10);
                    sensor_data[1] = (uint16_t)(hdc2080_read_temperature(&i2c_cfg) * 10);
                    sensor_data[2] = (uint16_t)(hdc2080_read_humidity(&i2c_cfg) * 10);
                    adc_dma_apply_config(&adc_cfg_ph);
                    adc_dma_start(phBuffer, 200);
                    adc_dma_wait();
                    sensor_data[3] = (uint16_t)(SEN0161_read(&ph_cfg, phBuffer, 200) * 10);
                    sensor_data[4] = (uint16_t)(ds18b20_read_temp() * 10);
                    comm_send_sensor(sensor_data, 5);
                    adc_dma_apply_config(&adc_cfg_us);
                    break;
                }

                case CMD_US:
                    comm_send_ack(CMD_US);
                    adc_dma_apply_config(&adc_cfg_us);
                    sonar_stream_enabled = true;
                    break;

                case CMD_STOP:
                    comm_send_ack(CMD_STOP);
                    sonar_stream_enabled = false;
                    break;

                default:
                    break;
            }
            cmd = CMD_NONE;
        }
        if(sonar_stream_enabled)
        {
            adc_dma_start(captureBuffer, NUM_SAMPLES);
            TUSS4470_trigger(&TUSS4470, tx_buff);
            adc_dma_wait();
            comm_send_sonar(captureBuffer, NUM_SAMPLES);
            sleep_ms(20);
        }
        else
        {
            sleep_ms(5);
        }
    }
}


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

TUSS4470_settings sSettings;
uint8_t tx_buff[2];
uint8_t rx_buff[2];

uint16_t captureBuffer[NUM_SAMPLES];

typedef enum {INIT, IDLE, SENSOR, US} state_t;
state_t device_state = INIT;

//void read_sensors(bmp085_calib_t *bmp, uint16_t *sensor_data);


int main() 
{
    // stdio_init_all(); 
    // udp_init_HAL();
    // sleep_ms(100);
    // // //TUSS4470 config////////////////////////////////////////////////////////////////////////////////////////////////////////
    
    // tx_buff[0] = 0x00;
    // tx_buff[1] = 0x00;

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
    // /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    // /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    // //ADC setup////
    // adc_init();
    // adc_gpio_init(26);
    // adc_select_input(0);
    // adc_fifo_setup(true, true, 1, false, false);

    // float clkdiv = 48000000.0f / 50000.0f - 96; 
    // adc_set_clkdiv(clkdiv);

    // //DMA setup////
    // uint dma_channel = dma_claim_unused_channel(true);
    // dma_channel_config dmaCfg = dma_channel_get_default_config(dma_channel);

    // channel_config_set_transfer_data_size(&dmaCfg, DMA_SIZE_16);
    // channel_config_set_read_increment(&dmaCfg, false);
    // channel_config_set_write_increment(&dmaCfg, true);

    // channel_config_set_dreq(&dmaCfg, DREQ_ADC);

    // // i2c_init(i2c0, 100 * 1000);
    // // gpio_set_function(PICO_DEFAULT_I2C_SDA_PIN, GPIO_FUNC_I2C);
    // // gpio_set_function(PICO_DEFAULT_I2C_SCL_PIN, GPIO_FUNC_I2C);
    // // gpio_pull_up(PICO_DEFAULT_I2C_SDA_PIN);
    // // gpio_pull_up(PICO_DEFAULT_I2C_SCL_PIN);

    // bmp085_calib_t bmp;
    // bmp085_init(i2c0);
    // bmp085_read_calibration(i2c0, 0x77, &bmp);
    // uint16_t sensor_data[3];

    // device_state = IDLE;

    // while(1) 
    // {  
    //     cyw43_arch_poll(); 
    //     switch(device_state)
    //     {
    //         case IDLE:
    //             if(cmd == CMD_RDY)
    //             {
    //                 device_state = SENSOR;
    //                 cmd = CMD_NONE;
    //             }
    //             else{device_state = IDLE;}
    //             //printf("idle\n");
    //             break;
    //         case SENSOR:
    //             //printf("sensor\n");
    //             read_sensors(&bmp, sensor_data);
    //             udp_send_data_HAL("sd\n");
    //             udp_send_data_uint16_HAL(sensor_data, 3);
    //             udp_send_data_HAL("ds\n"); 
    //         case US:
    //             if(cmd == CMD_SENSOR)
    //             {
    //                 cmd = CMD_NONE;
    //                 device_state = SENSOR;
    //                 break;
    //             }
    //             if(cmd == CMD_STOP)
    //             {
    //                 cmd = CMD_NONE;
    //                 device_state = IDLE;
    //                 break;
    //             }
    //             //printf("us\n");
    //             dma_channel_configure(dma_channel, &dmaCfg, captureBuffer, &adc_hw->fifo, NUM_SAMPLES, false);
    //             TUSS4470_trigger(&sSettings, tx_buff);
    //             dma_channel_start(dma_channel);
    //             adc_run(true);
    //             while (dma_channel_is_busy(dma_channel))
    //             {
    //                 cyw43_arch_poll();
    //             }
    //             adc_run(false);
    //             adc_fifo_drain();
    //             udp_send_data_HAL("sp\n");  
    //             for (int i = 0; i < NUM_SAMPLES; i += 200)
    //             {
    //                 udp_send_data_uint16_HAL(&captureBuffer[i], 200);
    //                 cyw43_arch_poll();
    //                 sleep_us(500);
    //             } 
    //             udp_send_data_HAL("ps\n");
    //             device_state = US;
    //             break;
    //         default:
    //             break;
    //     } 
    //     sleep_us(500);
    // }
}

// void read_sensors(bmp085_calib_t *bmp, uint16_t *sensor_data)
// {
//     sensor_data[0] = (uint16_t)(bmp085_get_pressure_hpa(i2c0, bmp, true) * 10);
//     sensor_data[1] = (uint16_t)(hdc2080_read_temperature(i2c0) * 10);
//     sensor_data[2] = (uint16_t)(hdc2080_read_humidity(i2c0) * 10);
// }
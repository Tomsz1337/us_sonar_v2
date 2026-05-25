#include "spi_hal.h"
#include <stdint.h>

void spi_hal_init(spi_config_t *spi_cfg)
{
    gpio_set_function(spi_cfg->sck_pin, GPIO_FUNC_SPI);
    gpio_set_function(spi_cfg->mosi_pin, GPIO_FUNC_SPI);
    gpio_set_function(spi_cfg->miso_pin, GPIO_FUNC_SPI);

    gpio_init(spi_cfg->csn_pin);
    gpio_set_dir(spi_cfg->csn_pin, true);
    gpio_put(spi_cfg->csn_pin, true);

    spi_init(spi_cfg->spi, spi_cfg->baud_rate);

    spi_set_format(spi_cfg->spi, spi_cfg->data_bits, spi_cfg->cpol, spi_cfg->cpha, spi_cfg->csbf);
} 

void spi_hal_write(spi_config_t *spi_cfg, uint8_t *tx_data, uint32_t length)
{
    gpio_put(spi_cfg->csn_pin, false);
    spi_write_blocking(spi_cfg->spi, tx_data, length);
    gpio_put(spi_cfg->csn_pin, true);
}

void spi_hal_read(spi_config_t *spi_cfg, uint8_t *tx_data,uint8_t *rx_data, uint32_t length)
{
    gpio_put(spi_cfg->csn_pin, false);
    spi_write_read_blocking(spi_cfg->spi, tx_data, rx_data, length);
    gpio_put(spi_cfg->csn_pin, true);    
}

spi_hal_diag_t spi_hal_get_diagnostics(const spi_config_t *spi_cfg)
{
    spi_hal_diag_t diag = {0};

    if(spi_cfg == NULL || spi_cfg->spi == NULL)
    {
        return diag;
    }

    // 1. Verify if the SPI peripheral is enabled (SSE bit in CR1 register)
    diag.is_enabled = (spi_get_hw(spi_cfg->spi)->cr1 & SPI_SSPCR1_SSE_BITS) ? true : false;

    // 2. Verify Pin Multiplexing (Function Select)
    if(gpio_get_function(spi_cfg->sck_pin) == GPIO_FUNC_SPI &&
       gpio_get_function(spi_cfg->mosi_pin) == GPIO_FUNC_SPI &&
       gpio_get_function(spi_cfg->miso_pin) == GPIO_FUNC_SPI)
    {
        diag.pins_mux_correct = true;
    }
    else
    {
        diag.pins_mux_correct = false;
    }

    // 3. Verify Chip Select Pin direction (Must be Output = true)
    diag.csn_dir_correct = gpio_get_dir(spi_cfg->csn_pin);

    // 4. Get the real operating baudrate from hardware clocks
    diag.actual_baudrate = spi_get_baudrate(spi_cfg->spi);

    // 5. Digital Loopback Test (Safe execution only if peripheral is alive)
    if(diag.is_enabled)
    {
        // Save original CR1 state to restore it later
        uint32_t original_cr1 = spi_get_hw(spi_cfg->spi)->cr1;

        // Force internal loopback mode (LBM bit in CR1)
        spi_get_hw(spi_cfg->spi)->cr1 |= SPI_SSPCR1_LBM_BITS;

        // Flush any stale data in the RX FIFO
        while(spi_is_readable(spi_cfg->spi))
        {
            (void)spi_get_hw(spi_cfg->spi)->dr;
        }

        uint8_t tx_pattern = 0x5A;
        uint8_t rx_pattern = 0x00;

        // Perform raw full-duplex transfer without touching the physical CS line
        spi_write_read_blocking(spi_cfg->spi, &tx_pattern, &rx_pattern, 1);

        if(rx_pattern == tx_pattern)
        {
            diag.loopback_passed = true;
        }
        else
        {
            diag.loopback_passed = false;
        }

        // Restore original configuration (removes Loopback bit)
        spi_get_hw(spi_cfg->spi)->cr1 = original_cr1;
    }

    return diag;
}
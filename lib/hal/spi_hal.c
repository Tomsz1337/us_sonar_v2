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

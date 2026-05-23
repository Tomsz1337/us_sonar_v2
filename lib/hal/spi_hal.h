#pragma once

#include <stdint.h>
#include "hardware/spi.h"
#include "hardware/gpio.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef void *SPI_Type;

/// Configuration structure for SPI interface
typedef struct {
    uint miso_pin;
    uint mosi_pin;
    uint csn_pin;
    uint sck_pin;
    SPI_Type spi;         ///< SPI instance (e.g., spi0 or spi1)
    uint8_t cpha;         ///< Clock Phase
    uint8_t cpol;         ///< Clock Polarity
    uint8_t csbf;         ///< Chip Select active level (1 = active high, 0 = active low)
    uint32_t data_bits;   ///< Number of bits per SPI frame
    uint32_t baud_rate;   ///< SPI clock speed in Hz
} spi_config_t;

/// Initialize the SPI interface
/// \param spi_cfg Pointer to SPI_Config structure
void spi_hal_init(spi_config_t *spi_cfg);

/// Write data over SPI
/// \param spi_cfg Pointer to SPI_Config structure
/// \param tx_data     Pointer to transmit buffer
/// \param length      Number of bytes to transmit
void spi_hal_write(spi_config_t *spi_cfg, uint8_t *tx_data, uint32_t length);

/// Write and read data over SPI (full-duplex)
/// \param spi_cfg Pointer to SPI_Config structure
/// \param tx_data     Pointer to transmit buffer
/// \param rx_data     Pointer to receive buffer
/// \param length      Number of bytes to transmit/receive
void spi_hal_read(spi_config_t *spi_cfg, uint8_t *tx_data, uint8_t *rx_data, uint32_t length);

#ifdef __cplusplus
}
#endif

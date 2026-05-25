#pragma once

#include <stdint.h>
#include "hardware/spi.h"
#include "hardware/gpio.h"

#ifdef __cplusplus
extern "C" {
#endif

/// Configuration structure for SPI interface
typedef struct {
    uint miso_pin;
    uint mosi_pin;
    uint csn_pin;
    uint sck_pin;
    spi_inst_t *spi;            ///< SPI instance (e.g., spi0 or spi1)
    uint8_t cpha;               ///< Clock Phase
    uint8_t cpol;               ///< Clock Polarity
    uint8_t csbf;               ///< Chip Select active level (1 = active high, 0 = active low)
    uint32_t data_bits;         ///< Number of bits per SPI frame
    uint32_t baud_rate;         ///< SPI clock speed in Hz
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

typedef struct {
    bool is_enabled;          // Check if SPI clock and peripheral are active
    bool pins_mux_correct;    // Check if SCK, MOSI, MISO are mapped to GPIO_FUNC_SPI
    bool csn_dir_correct;     // Check if CSN pin is set as OUTPUT
    uint32_t actual_baudrate; // Read back the real clock speed from HW registers
    bool loopback_passed;     // Result of the internal digital loopback test
} spi_hal_diag_t;

/// Get diagnostic data for a specific SPI configuration
/// \param spi_cfg Pointer to spi_config_t structure
/// \return spi_hal_diag_t Structure containing the diagnostic results
spi_hal_diag_t spi_hal_get_diagnostics(const spi_config_t *spi_cfg);

#ifdef __cplusplus
}
#endif

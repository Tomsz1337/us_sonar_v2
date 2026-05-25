#ifndef UART_HAL_H
#define UART_HAL_H

#include "pico/stdlib.h"
#include "hardware/uart.h"
#include <stdint.h>

typedef struct {
    uart_inst_t *inst;
    uint tx_pin;
    uint rx_pin;
    uint baud_rate;
} uart_config_t;

void uart_hal_init(const uart_config_t *config);
bool uart_hal_is_readable(uart_inst_t *uart);
uint8_t uart_hal_getc(uart_inst_t *uart);

typedef struct {
    bool is_enabled;          ///< Check if the UART peripheral clock is active
    bool pins_mux_correct;    ///< Check if TX/RX pins are mapped to GPIO_FUNC_UART
    uint32_t actual_baudrate; ///< Read back the real baudrate from HW registers
    bool loopback_passed;     ///< Result of the internal digital loopback test
} uart_hal_diag_t;

/** Retrieves comprehensive diagnostic data for the configured UART peripheral. */
uart_hal_diag_t uart_hal_get_diagnostics(const uart_config_t *config);

#endif
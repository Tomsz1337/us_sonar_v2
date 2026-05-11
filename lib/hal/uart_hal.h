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

#endif
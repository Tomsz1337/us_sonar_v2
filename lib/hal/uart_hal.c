#include "uart_hal.h"

void uart_hal_init(const uart_config_t *config) {
    uart_init(config->inst, config->baud_rate);
    gpio_set_function(config->tx_pin, GPIO_FUNC_UART);
    gpio_set_function(config->rx_pin, GPIO_FUNC_UART);
    uart_set_hw_flow(config->inst, false, false);
    uart_set_format(config->inst, 8, 1, UART_PARITY_NONE);
}

bool uart_hal_is_readable(uart_inst_t *uart) {
    return uart_is_readable(uart);
}

uint8_t uart_hal_getc(uart_inst_t *uart) {
    return uart_getc(uart);
}
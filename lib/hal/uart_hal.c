#include "uart_hal.h"

static uint baudrate;

void uart_hal_init(const uart_config_t *config) 
{
    baudrate = uart_init(config->inst, config->baud_rate);
    gpio_set_function(config->tx_pin, GPIO_FUNC_UART);
    gpio_set_function(config->rx_pin, GPIO_FUNC_UART);
    uart_set_hw_flow(config->inst, false, false);
    uart_set_format(config->inst, 8, 1, UART_PARITY_NONE);
}

bool uart_hal_is_readable(uart_inst_t *uart)
{
    return uart_is_readable(uart);
}

uint8_t uart_hal_getc(uart_inst_t *uart) 
{
    return uart_getc(uart);
}

uart_hal_diag_t uart_hal_get_diagnostics(const uart_config_t *config)
{
    uart_hal_diag_t diag = {0};

    if (config == NULL || config->inst == NULL)
    {
        return diag;
    }

    diag.is_enabled = (uart_get_hw(config->inst)->cr & UART_UARTCR_UARTEN_BITS) ? true : false;

    if (gpio_get_function(config->tx_pin) == GPIO_FUNC_UART &&
        gpio_get_function(config->rx_pin) == GPIO_FUNC_UART)
    {
        diag.pins_mux_correct = true;
    }
    else
    {
        diag.pins_mux_correct = false;
    }

    diag.actual_baudrate = baudrate;

    return diag;
}
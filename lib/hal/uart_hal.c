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

    // 1. Verify if the UART peripheral is enabled (UARTEN bit in UARTCR register)
    diag.is_enabled = (uart_get_hw(config->inst)->cr & UART_UARTCR_UARTEN_BITS) ? true : false;

    // 2. Verify Pin Multiplexing (Function Select)
    if (gpio_get_function(config->tx_pin) == GPIO_FUNC_UART &&
        gpio_get_function(config->rx_pin) == GPIO_FUNC_UART)
    {
        diag.pins_mux_correct = true;
    }
    else
    {
        diag.pins_mux_correct = false;
    }

    // 3. Get the real operating baudrate from hardware clock registers
    diag.actual_baudrate = baudrate;

    // 4. Digital Loopback Test (Only run if the peripheral is enabled)
    if (diag.is_enabled)
    {
        // Save original Control Register state 
        uint32_t original_cr = uart_get_hw(config->inst)->cr;

        // Enable internal loopback mode (LBE bit in UARTCR)
        uart_get_hw(config->inst)->cr |= UART_UARTCR_LBE_BITS;

        // Flush RX FIFO 
        while (uart_is_readable(config->inst))
        {
            (void)uart_get_hw(config->inst)->dr;
        }

        uint8_t tx_byte = 0x55;
        
        // Write byte directly to hardware data register
        uart_get_hw(config->inst)->dr = tx_byte;
        sleep_us(10); 

        // Verify if byte returned through loopback back to RX FIFO
        if (uart_is_readable(config->inst))
        {
            uint8_t rx_byte = (uint8_t)(uart_get_hw(config->inst)->dr & 0xFF);
            if (rx_byte == tx_byte)
            {
                diag.loopback_passed = true;
            }
            else
            {
                diag.loopback_passed = false;
            }
        }
        else
        {
            diag.loopback_passed = false;
        }

        // Restore original configuration (removes Loopback bit)
        uart_get_hw(config->inst)->cr = original_cr;
    }

    return diag;
}
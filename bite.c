#include "bite.h"

#include "spi_hal.h"
#include "uart_hal.h"
#include "pulse_gen.h"

#include "tuss4470.h"

extern const spi_config_t spi_cfg;
extern const uart_config_t uart_cfg;

extern TUSS4470_config TUSS4470;

bool BITE_Test_SPI_HAL(void)
{
    LOG_INFO("--- SPI HAL Peripheral Diagnostics ---");

    spi_hal_diag_t diag = spi_hal_get_diagnostics(&spi_cfg);

    // 1. Clock state validation
    if(diag.is_enabled)
    {
        LOG_INFO("  SPI Hardware State: [ ENABLED ]");
    }
    else
    {
        LOG_ERROR("  [FAULT] SPI Peripheral is disabled in hardware! Check initialization.");
        return false;
    }

    // 2. Pinout configuration validation
    if(diag.pins_mux_correct)
    {
        LOG_INFO("  GPIO Pin Muxing:     [ OK ] (SCK, MOSI, MISO mapped to SPI)");
    }
    else
    {
        LOG_ERROR("  [FAULT] GPIO Pin Mux Error! Check SCK(%d), MOSI(%d), or MISO(%d) configuration.", 
                  spi_cfg.sck_pin, spi_cfg.mosi_pin, spi_cfg.miso_pin);
        return false;
    }

    // 3. Chip Select validation
    if(diag.csn_dir_correct)
    {
        LOG_INFO("  CSN Pin Direction:   [ OK ] (Set as Output)");
    }
    else
    {
        LOG_ERROR("  [FAULT] CSN Pin (%d) Configuration Error! Must be configured as Output.", spi_cfg.csn_pin);
        return false;
    }

    // 4. Clock Speed report
    LOG_INFO("  Configured Baudrate: %d Hz", spi_cfg.baud_rate);
    LOG_INFO("  Actual HW Baudrate:  %d Hz", diag.actual_baudrate);

    // 5. Loopback validation
    if(diag.loopback_passed)
    {
        LOG_INFO("  Internal Loopback:   [ PASSED ] (MCU digital logic is correct)");
    }
    else
    {
        LOG_ERROR("  [FAULT] Internal Loopback FAILED! Digital routing inside the MCU is corrupted.");
        return false;
    }

    return true;
}
bool BITE_Test_UART_HAL(void)
{
    LOG_INFO("--- UART HAL Peripheral Diagnostics ---");

    uart_hal_diag_t diag = uart_hal_get_diagnostics(&uart_cfg);

    // 1. Clock state validation
    if (diag.is_enabled)
    {
        LOG_INFO("  UART Hardware State: [ ENABLED ]");
    }
    else
    {
        LOG_ERROR("  [FAULT] UART Peripheral is disabled in hardware! Check initialization.");
        return false;
    }

    // 2. Pinout configuration validation
    if (diag.pins_mux_correct)
    {
        LOG_INFO("  GPIO Pin Multiplexing: [ OK ] (TX and RX mapped to UART)");
    }
    else
    {
        LOG_ERROR("  [FAULT] GPIO Pin Mux Error! Check TX(%d) or RX(%d) configuration.", 
                  uart_cfg.tx_pin, uart_cfg.rx_pin);
        return false;
    }

    // 3. Clock Speed report
    LOG_INFO("  Configured Baudrate: %d bps", uart_cfg.baud_rate);
    LOG_INFO("  Actual HW Baudrate:  %d bps", diag.actual_baudrate);

    // 4. Loopback validation
    if (diag.loopback_passed)
    {
        LOG_INFO("  Internal Loopback:   [ PASSED ] (MCU digital core routing is correct)");
    }
    else
    {
        LOG_ERROR("  [FAULT] Internal Loopback FAILED! PL011 digital logic check failure.");
        return false;
    }

    return true;
}
bool BITE_Test_PIO_HAL(void)
{
    LOG_INFO("--- PIO Pulse Generator Diagnostics ---");

    pulse_gen_diag_t diag = pio_hal_get_diagnostics(&TUSS4470.pg_cfg);

    // 1. Verify general peripheral clocking
    if (diag.pio_clock_enabled)
    {
        LOG_INFO("  PIO Clock Gen:     [ OK ] (Clock divider initialized)");
    }
    else
    {
        LOG_ERROR("  [FAULT] PIO Clock Divider is 0! State machine is uninitialized.");
        return false;
    }

    // 2. Verify state machine operational status
    if (diag.is_enabled)
    {
        LOG_INFO("  State Machine %d:   [ RUNNING ]", TUSS4470.pg_cfg->sm);
    }
    else
    {
        // Warning instead of error because pulse generators are often started dynamically
        LOG_WARN("  [ALERT] State Machine %d is currently IDLE/STOPPED.", TUSS4470.pg_cfg->sm);
    }

    // 3. Verify hardware pin routing
    if (diag.pin_mux_correct)
    {
        LOG_INFO("  GPIO Pin Muxing:   [ OK ] (Pin %d assigned to PIO)", TUSS4470.pg_cfg->pin);
    }
    else
    {
        LOG_ERROR("  [FAULT] GPIO Pin Mux Error! Pin %d is not configured for PIO operation.", TUSS4470.pg_cfg->pin);
        return false;
    }

    // 4. Report current execution point
    LOG_INFO("  Current Exec PC:   Address %d (Range: 0-31)", diag.program_counter);

    return true;
}

bool BITE_Test_TUSS4470(void) 
{
    LOG_INFO("--- TUSS4470 Detailed Diagnostics ---");
    
    TUSS4470_Diag_t tuss_diag = TUSS4470_GetDiagnostics();

    if(!tuss_diag.communication_ok) 
    {
        LOG_ERROR("SPI: NO COMMUNICATION! Invalid DEVICE_ID. Read: 0x%02X (Expected: 0xB9)", tuss_diag.device_id);
        return false;
    }

    LOG_INFO("  SPI Comm:       [ OK ] (TUSS4470 detected, ID: 0xB9)");
    LOG_INFO("  Silicon Rev:    0x%02X (Expected: 0x02)", tuss_diag.rev_id);
    LOG_INFO("  Raw DEV_STAT:   0x%02X", tuss_diag.fault_status);

    bool hardware_ok = true;

    if(tuss_diag.vdrv_ready) 
    {
        LOG_INFO("  VDRV Voltage:   [ OK ] (Regulator voltage stable)");
    } 
    else 
    {
        LOG_ERROR("  [FAULT] VDRV Low! Voltage below configured threshold. Check VPWR supply.");
        hardware_ok = false;
    }

    if(tuss_diag.ee_crc_flt) 
    {
        LOG_ERROR("  [FAULT] EE_CRC_FLT! Internal memory CRC checksum error.");
        hardware_ok = false;
    }
    
    if(tuss_diag.pulse_num_flt) 
    {
        LOG_WARN("  [ALERT] PULSE_NUM_FLT! Driver did not transmit the configured number of BURST pulses.");
    }

    if(tuss_diag.drv_pulse_flt) 
    {
        LOG_ERROR("  [FAULT] DRV_PULSE_FLT! Driver stuck in a single state during burst mode.");
        hardware_ok = false;
    }

    if(hardware_ok && !tuss_diag.pulse_num_flt) 
    {
        LOG_INFO("  Overall Status: TUSS4470 fully operational.");
    }

    return hardware_ok;
}
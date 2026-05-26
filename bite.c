#include "bite.h"

#include "spi_hal.h"
#include "uart_hal.h"
#include "pulse_gen.h"
#include "onewire_hal.h"
#include "i2c_hal.h"
#include "adc_dma_hal.h"

#include "TUSS4470.h"
#include "SEN0161.h"

extern const spi_config_t spi_cfg;
extern const uart_config_t uart_cfg;
extern const i2c_config_t i2c_cfg;
extern const adc_dma_config_t us_cfg;
extern const adc_dma_config_t ph_cfg;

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
bool BITE_Test_OneWire_HAL(void)
{
    LOG_INFO("--- OneWire PIO HAL Diagnostics ---");

    onewire_diag_t diag = onewire_get_diagnostics();

    // 1. Verify PIO State Machine state
    if (diag.pio_enabled)
    {
        LOG_INFO("  PIO State Machine: [ RUNNING ]");
    }
    else
    {
        LOG_ERROR("  [FAULT] OneWire PIO State Machine is not running! Check onewire_init execution.");
        return false;
    }

    // 2. Verify hardware pin muxing
    if (diag.pin_mux_correct)
    {
        LOG_INFO("  GPIO Pin Multiplexing: [ OK ]");
    }
    else
    {
        LOG_ERROR("  [FAULT] GPIO Pin Mux Error! Pin is not assigned to the correct PIO instance.");
        return false;
    }

    // 3. Electrical bus line validation (Crucial for OneWire)
    if (diag.line_idle_high)
    {
        LOG_INFO("  Bus Electrical State: [ OK ] (Line is HIGH, Pull-up resistor detected)");
    }
    else
    {
        LOG_ERROR("  [FAULT] OneWire Bus is LOW! Missing external pull-up resistor or line shorted to GND.");
        return false;
    }

    // 4. Report active execution pointer
    LOG_INFO("  Current PIO PC:    Address %d", diag.program_counter);

    return true;
}
bool BITE_Test_I2C_HAL(void)
{
    LOG_INFO("--- I2C HAL Peripheral Diagnostics ---");

    i2c_hal_diag_t diag = i2c_hal_get_diagnostics(&i2c_cfg);

    // 1. Check controller hardware state
    if (diag.is_enabled)
    {
        LOG_INFO("  I2C Hardware State: [ ENABLED ]");
    }
    else
    {
        LOG_ERROR("  [FAULT] I2C Peripheral is disabled in hardware! Check initialization layout.");
        return false;
    }

    // 2. Check pin assignment
    if (diag.pins_mux_correct)
    {
        LOG_INFO("  GPIO Pin Multiplexing: [ OK ] (SDA and SCL mapped to I2C)");
    }
    else
    {
        LOG_ERROR("  [FAULT] GPIO Pin Mux Error! Check SDA(%d) or SCL(%d) configuration.", 
                  i2c_cfg.sda_pin, i2c_cfg.scl_pin);
        return false;
    }

    // 3. Electrical bus lines validation (Crucial to detect broken hardware)
    bool electrical_ok = true;

    if (diag.sda_idle_high)
    {
        LOG_INFO("  SDA Line State:       [ HIGH ] (Pull-up detected)");
    }
    else
    {
        LOG_ERROR("  [FAULT] SDA Line is LOW! Missing pull-up resistor or bus is shorted to GND.");
        electrical_ok = false;
    }

    if (diag.scl_idle_high)
    {
        LOG_INFO("  SCL Line State:       [ HIGH ] (Pull-up detected)");
    }
    else
    {
        LOG_ERROR("  [FAULT] SCL Line is LOW! Missing pull-up resistor or line is stuck.");
        electrical_ok = false;
    }

    if (!electrical_ok)
    {
        return false;
    }

    // 4. Clock speed verification
    LOG_INFO("  Configured Baudrate:  %d Hz", i2c_cfg.baudrate);
    LOG_INFO("  Actual HW Baudrate:   %d Hz", diag.actual_baudrate);

    return true;
}
bool BITE_Test_ADC_DMA_HAL(adc_dma_config_t *dev_cfg)
{
    LOG_INFO("--- ADC-DMA Engine Diagnostics ---");

    adc_dma_hal_diag_t diag = adc_dma_hal_get_diagnostics(&dev_cfg);

    // 1. Check ADC clock and core power state
    if (diag.adc_enabled)
    {
        LOG_INFO("  ADC Core State:     [ ENABLED ]");
    }
    else
    {
        LOG_ERROR("  [FAULT] ADC Hardware block is disabled! Check adc_dma_init placement.");
        return false;
    }

    // 2. Check physical pin mapping
    if (diag.pin_analog_mode)
    {
        LOG_INFO("  GPIO Analog Config: [ OK ] (Digital buffers disabled on pin %d)", dev_cfg->gpio_pin);
    }
    else
    {
        LOG_ERROR("  [FAULT] GPIO Pin %d Mux Error! Digital pads are active. Must be pure analog input.", 
                  dev_cfg->gpio_pin);
        return false;
    }

    // 3. Check DMA subsystem state
    if (diag.dma_channel_valid)
    {
        LOG_INFO("  DMA Channel Allocation: [ OK ] (Channel %d active)", dev_cfg->channel);
        
        // Extract specific bit flags from the raw DMA control register for advanced analysis
        // Bit 24: BUSY, Bit 29: AHB_ERR (Bus transfer error)
        bool dma_busy = (diag.dma_ctrl_status & (1u << 24)) ? true : false;
        bool dma_err  = (diag.dma_ctrl_status & (1u << 29)) ? true : false;

        if (dma_err)
        {
            LOG_ERROR("  [FAULT] DMA Engine reported an AHB Bus Error (0x%08X)! Invalid buffer pointer address.", 
                      diag.dma_ctrl_status);
            return false;
        }
        
        if (dma_busy)
        {
            LOG_WARN("  [ALERT] DMA Engine is currently BUSY transferring data. Ongoing acquisition active.");
        }
        else
        {
            LOG_INFO("  DMA Engine State:   [ READY ] (Idle, waiting for ADC trigger)");
        }
    }
    else
    {
        LOG_ERROR("  [FAULT] Invalid DMA channel assigned to ADC subsystem.");
        return false;
    }

    LOG_INFO("  Target Sample Rate: %.1f Hz", dev_cfg->sample_rate);

    return true;
}

bool BITE_Test_Sonar_Subsystem(void)
{
    LOG_INFO("==================================================");
    LOG_INFO("BITE: Starting SONAR (TUSS4470) Subsystem Test...");
    LOG_INFO("==================================================");

    bool subsystem_ok = true;

    // 1. Layer 1: Hardware Abstraction Layer Checks
    if (subsystem_ok && !BITE_Test_SPI_HAL())
    {
        LOG_ERROR("  [HAL FAULT] SPI communication core failure! Aborting.");
        subsystem_ok = false;
    }

    if (subsystem_ok && !BITE_Test_PIO_HAL())
    {
        LOG_ERROR("  [HAL FAULT] PIO Pulse Generator failure! Aborting.");
        subsystem_ok = false;
    }

    if (subsystem_ok && !BITE_Test_ADC_DMA_HAL(&us_cfg))
    {
        LOG_ERROR("  [HAL FAULT] ADC-DMA Engine configuration failure! Aborting.");
        subsystem_ok = false;
    }

    // 2. Layer 2: Chip Specific Communication & Status Check
    if (subsystem_ok)
    {
        LOG_INFO("[LAYER 2] Communicating with TUSS4470 Controller...");

        TUSS4470_Diag_t tuss_diag = TUSS4470_GetDiagnostics();

        if (!tuss_diag.communication_ok)
        {
            LOG_ERROR("  [FAULT] SPI Bus works, but TUSS4470 is not responding!");
            LOG_ERROR("  Read ID: 0x%02X (Expected: 0xB9)", tuss_diag.device_id);
            subsystem_ok = false;
        }
        else
        {
            LOG_INFO("  Sensor Connection:  [ OK ]");
            LOG_INFO("  Silicon Revision:   0x%02X", tuss_diag.rev_id);
            LOG_INFO("  Raw Status Register: 0x%02X", tuss_diag.fault_status);

            if (!tuss_diag.vdrv_ready)
            {
                LOG_ERROR("  [FAULT] VDRV Low! Transducer boost voltage dropped below threshold. Check VPWR.");
                subsystem_ok = false;
            }

            if (tuss_diag.ee_crc_flt)
            {
                LOG_ERROR("  [FAULT] EE_CRC_FLT! Internal chip memory checksum is corrupted.");
                subsystem_ok = false;
            }

            if (tuss_diag.drv_pulse_flt)
            {
                LOG_ERROR("  [FAULT] DRV_PULSE_FLT! Transmitter driver got stuck during generation.");
                subsystem_ok = false;
            }

            if (tuss_diag.pulse_num_flt)
            {
                LOG_WARN("  [ALERT] PULSE_NUM_FLT! Wrong number of burst pulses transmitted.");
            }
        }
    }

    if (subsystem_ok)
    {
        LOG_INFO("SUCCESS: Sonar Subsystem is hardware-ready!");
    }
    else
    {
        LOG_ERROR("FAILURE: Sonar Subsystem diagnostic failed!");
    }

    LOG_INFO("==================================================");
    return subsystem_ok;
}
bool BITE_Test_PH_Subsystem(void)
{
    LOG_INFO("==================================================");
    LOG_INFO("BITE: Starting pH Sensor (SEN0161) Subsystem Test.");
    LOG_INFO("==================================================");

    bool subsystem_ok = true;

    // 1. Layer 1: Hardware Abstraction Layer Check
    if (!BITE_Test_ADC_DMA_HAL(&ph_cfg))
    {
        LOG_ERROR("  [HAL FAULT] ADC-DMA configuration failure for pH channel! Aborting.");
        subsystem_ok = false;
    }

    // 2. Layer 2: Sensor Physical Integrity Check
    if (subsystem_ok)
    {
        LOG_INFO("[LAYER 2] Analyzing pH Probe Signal Integrity...");
        SEN0161_Diag_t ph_diag = SEN0161_GetDiagnostics(&ph_cfg);

        LOG_INFO("  Read ADC Voltage:   %.3f V", ph_diag.raw_voltage);
        LOG_INFO("  Calculated pH:      %.2f", ph_diag.estimated_ph);

        if (!ph_diag.sensor_connected)
        {
            if (ph_diag.adc_saturation_low)
            {
                LOG_ERROR("  [FAULT] ADC Saturation Low! Probe shorted to GND or disconnected.");
            }
            if (ph_diag.adc_saturation_high)
            {
                LOG_ERROR("  [FAULT] ADC Saturation High! Signal line shorted to VCC.");
            }
            subsystem_ok = false;
        }
        else if (ph_diag.estimated_ph < 2.0f || ph_diag.estimated_ph > 12.0f)
        {
            LOG_WARN("  [ALERT] Out of typical water pH range! Clean or calibrate probe.");
        }
        else
        {
            LOG_INFO("  Sensor Status:      [ OK ]");
        }
    }

    if (subsystem_ok)
    {
        LOG_INFO("SUCCESS: pH Sensor Subsystem is fully operational!");
    }
    else
    {
        LOG_ERROR("FAILURE: pH Sensor Subsystem diagnostic failed!");
    }

    LOG_INFO("==================================================");
    return subsystem_ok;
}


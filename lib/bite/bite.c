#include "bite.h"

#include "spi_hal.h"
#include "uart_hal.h"
#include "pulse_gen.h"
#include "onewire_hal.h"
#include "i2c_hal.h"
#include "adc_dma_hal.h"

#include "TUSS4470.h"
#include "SEN0161.h"
#include "NEO6M.h"
#include "HDC2080.h"
#include "DS18B20.h"
#include "BMP085.h"

#include "comm.h"

extern spi_config_t spi_cfg;
extern uart_config_t uart_cfg;
extern i2c_config_t i2c_cfg;
extern adc_dma_config_t adc_cfg_us;
extern adc_dma_config_t adc_cfg_us;

extern TUSS4470_config TUSS4470;
extern bmp085_calib_t bmp;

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

    pulse_gen_diag_t diag = pio_hal_get_diagnostics(TUSS4470.pg_cfg);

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

    adc_dma_hal_diag_t diag = adc_dma_hal_get_diagnostics(dev_cfg);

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

    if (subsystem_ok && !BITE_Test_ADC_DMA_HAL(&adc_cfg_us))
    {
        LOG_ERROR("  [HAL FAULT] ADC-DMA Engine configuration failure! Aborting.");
        subsystem_ok = false;
    }

    // 2. Layer 2: Chip Specific Communication & Status Check
    if (subsystem_ok)
    {
        LOG_INFO("[LAYER 2] Communicating with TUSS4470 Controller...");

        TUSS4470_Diag_t tuss_diag = TUSS4470_GetDiagnostics(&TUSS4470);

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
    if (!BITE_Test_ADC_DMA_HAL(&adc_cfg_us))
    {
        LOG_ERROR("  [HAL FAULT] ADC-DMA configuration failure for pH channel! Aborting.");
        subsystem_ok = false;
    }

    // 2. Layer 2: Sensor Physical Integrity Check
    if (subsystem_ok)
    {
        LOG_INFO("[LAYER 2] Analyzing pH Probe Signal Integrity...");
        SEN0161_Diag_t ph_diag = SEN0161_GetDiagnostics(&adc_cfg_us);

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
bool BITE_Test_GPS_Subsystem(void)
{
    LOG_INFO("==================================================");
    LOG_INFO("BITE: Starting GPS (NEO-6M) Subsystem Test...");
    LOG_INFO("==================================================");

    bool subsystem_ok = true;

    // 1. Layer 1: Hardware Abstraction Layer Check
    // Verifies if the MCU UART peripheral is enabled and pins are muxed correctly
    if (subsystem_ok && !BITE_Test_UART_HAL())
    {
        LOG_ERROR("  [HAL FAULT] UART communication core failure! Aborting.");
        subsystem_ok = false;
    }

    // 2. Layer 2: GPS Stream and Parser Integrity Check
    if (subsystem_ok)
    {
        LOG_INFO("[LAYER 2] Processing GPS NMEA Data Stream...");
        
        for (int i = 0; i < 50; i++)
        {
            gps_driver_process();
            sleep_ms(5);
        }

        gps_diag_t gps_diag = gps_driver_get_diagnostics();

        // Verify if characters are actually arriving from the module
        if (!gps_diag.uart_data_received)
        {
            LOG_ERROR("  [FAULT] No NMEA data stream detected! Check if GPS TX is wired to MCU RX.");
            subsystem_ok = false;
        }
        else
        {
            LOG_INFO("  UART Data Stream:   [ ACTIVE ] ($ signs successfully parsed)");
            LOG_INFO("  Satellites Tracked: %d", gps_diag.satellites);

            // Verify satellite structural FIX status
            if (!gps_diag.is_fixed)
            {
                LOG_WARN("  [ALERT] GPS Position is NOT FIXED! (Device is working, but needs outdoor view).");
            }
            else
            {
                LOG_INFO("  GPS Hardware Fix:   [ 2D/3D FIXED ]");
                LOG_INFO("  Current Latitude:   %.6f", gps_get_latitude());
                LOG_INFO("  Current Longitude:  %.6f", gps_get_longitude());
                LOG_INFO("  Current Altitude:   %.1f m", gps_get_altitude());
            }

            if (!gps_diag.valid_rmc)
            {
                LOG_WARN("  [ALERT] GPRMC sentence reports warning flag ('V' - invalid data).");
            }
        }
    }

    if (subsystem_ok)
    {
        LOG_INFO("SUCCESS: GPS Subsystem is hardware-ready!");
    }
    else
    {
        LOG_ERROR("FAILURE: GPS Subsystem diagnostic failed!");
    }

    LOG_INFO("==================================================");
    return subsystem_ok;
}
bool BITE_Test_HDC2080_Subsystem(void)
{
    LOG_INFO("==================================================");
    LOG_INFO("BITE: Starting HDC2080 (Env Sensor) Subsystem Test.");
    LOG_INFO("==================================================");

    bool subsystem_ok = true;

    // 1. Layer 1: Hardware Abstraction Layer Check
    // Verifies if the MCU I2C controller is running and pull-up resistors are holding lines HIGH
    if (subsystem_ok && !BITE_Test_I2C_HAL())
    {
        LOG_ERROR("  [HAL FAULT] I2C communication core failure! Aborting.");
        subsystem_ok = false;
    }

    // 2. Layer 2: Chip Communication and ID Verification
    if (subsystem_ok)
    {
        LOG_INFO("[LAYER 2] Authenticating HDC2080 Chip ID via I2C...");

        hdc2080_diag_t hdc_diag = hdc2080_get_diagnostics(&i2c_cfg);

        if (!hdc_diag.i2c_ack_ok)
        {
            LOG_ERROR("  [FAULT] Sensor is not acknowledging I2C address (0x40)! Device missing or unpowered.");
            subsystem_ok = false;
        }
        else
        {
            LOG_INFO("  I2C Address ACK:    [ OK ]");
            LOG_INFO("  Manufacturer ID:    0x%04X (Expected: 0x5449)", hdc_diag.manufacturer_id);
            LOG_INFO("  Device ID:          0x%04X (Expected: 0x07D0)", hdc_diag.device_id);

            if (!hdc_diag.device_id_match)
            {
                LOG_ERROR("  [FAULT] Component identity mismatch! Wrong chip or clone detected on the bus.");
                subsystem_ok = false;
            }
            else
            {
                LOG_INFO("  Silicon Identity:   [ VERIFIED TI HDC2080 ]");
                
                // Perform a quick functional sanity check of data conversion
                float temp = hdc2080_read_temperature(&i2c_cfg);
                float hum = hdc2080_read_humidity(&i2c_cfg);

                LOG_INFO("  Current Ambient T:  %.2f *C", temp);
                LOG_INFO("  Current Ambient H:  %.2f %%", hum);

                // Basic operational boundaries check (Sanity test)
                if (temp < -35.0f || temp > 75.0f || hum < 0.0f || hum > 100.0f)
                {
                    LOG_WARN("  [ALERT] Environmental values out of normal limits. Conversion sanity failure.");
                }
                else
                {
                    LOG_INFO("  Sensor Data Status: [ VALID ]");
                }
            }
        }
    }

    // Final Status Report inside the frame
    if (subsystem_ok)
    {
        LOG_INFO("SUCCESS: HDC2080 Subsystem is fully operational!");
    }
    else
    {
        LOG_ERROR("FAILURE: HDC2080 Subsystem diagnostic failed!");
    }

    // Single frame closer - always executes
    LOG_INFO("==================================================");
    return subsystem_ok;
}
bool BITE_Test_DS18B20_Subsystem(void)
{
    LOG_INFO("==================================================");
    LOG_INFO("BITE: Starting DS18B20 (Water Temp) Subsystem Test");
    LOG_INFO("==================================================");

    bool subsystem_ok = true;

    // 1. Layer 1: Hardware Abstraction Layer Check
    // Verifies if the PIO State Machine is running and the line is pulled HIGH
    if (subsystem_ok && !BITE_Test_OneWire_HAL())
    {
        LOG_ERROR("  [HAL FAULT] OneWire PIO engine failure! Aborting.");
        subsystem_ok = false;
    }

    // 2. Layer 2: Sensor Specific Protocol & Integrity Check
    if (subsystem_ok)
    {
        LOG_INFO("[LAYER 2] Interrogating DS18B20 Scratchpad over OneWire...");

        ds18b20_diag_t ds_diag = ds18b20_get_diagnostics();

        if (!ds_diag.presence_detected)
        {
            LOG_ERROR("  [FAULT] No Presence Pulse detected! Sensor is missing, broken or dead.");
            subsystem_ok = false;
        }
        else
        {
            LOG_INFO("  OneWire Device:     [ RESPONDING ]");
            
            if (!ds_diag.crc_valid)
            {
                LOG_ERROR("  [FAULT] OneWire CRC8 Mismatch! Data stream corrupted by electromagnetic noise.");
                subsystem_ok = false;
            }
            else
            {
                LOG_INFO("  Data Integrity:     [ CRC OK ]");
                
                // Read actual physical temperature to report in log
                float water_temp = ds18b20_read_temp();
                
                LOG_INFO("  Current Water Temp: %.2f *C", water_temp);

                if (ds_diag.power_error_85c)
                {
                    LOG_WARN("  [ALERT] Sensor reporting default +85 *C! Conversion failed or parasitic power drop.");
                }
                
                // Real-world water temperature boundaries check
                if (water_temp < -2.0f || water_temp > 45.0f)
                {
                    LOG_WARN("  [ALERT] Temperature value is outside typical aquatic boundaries.");
                }
                else
                {
                    LOG_INFO("  Sensor Data Status: [ VALID ]");
                }
            }
        }
    }

    // Final Status Report inside the frame
    if (subsystem_ok)
    {
        LOG_INFO("SUCCESS: DS18B20 Subsystem is fully operational!");
    }
    else
    {
        LOG_ERROR("FAILURE: DS18B20 Subsystem diagnostic failed!");
    }

    // Single frame closer - always executes
    LOG_INFO("==================================================");
    return subsystem_ok;
}
bool BITE_Test_BMP085_Subsystem(void)
{
    LOG_INFO("==================================================");
    LOG_INFO("BITE: Starting BMP085 (Baro Sensor) Subsystem Test");
    LOG_INFO("==================================================");

    bool subsystem_ok = true;

    // 1. Layer 1: Hardware Abstraction Layer Check
    if (subsystem_ok && !BITE_Test_I2C_HAL())
    {
        LOG_ERROR("  [HAL FAULT] I2C communication core failure! Aborting.");
        subsystem_ok = false;
    }

    // 2. Layer 2: Sensor Specific Verification
    if (subsystem_ok)
    {
        LOG_INFO("[LAYER 2] Checking Barometric Sensor Identity & ROM...");

        bmp085_diag_t bmp_diag = bmp085_get_diagnostics(&i2c_cfg, &bmp);

        if (!bmp_diag.i2c_ack_ok)
        {
            LOG_ERROR("  [FAULT] Sensor is not responding or Chip ID mismatch! Read ID: 0x%02X (Expected: 0x55)", 
                      bmp_diag.chip_id);
            subsystem_ok = false;
        }
        else
        {
            LOG_INFO("  I2C Address ACK:    [ OK ]");
            LOG_INFO("  Sensor Chip ID:     0x%02X (Verified BMP085/BMP180)", bmp_diag.chip_id);

            if (!bmp_diag.calib_data_valid)
            {
                LOG_ERROR("  [FAULT] Factory calibration data is corrupted or unread!");
                subsystem_ok = false;
            }
            else
            {
                LOG_INFO("  EEPROM Calib ROM:   [ VALID ]");

                // Read current atmospheric pressure to verify data pipeline conversion
                // pass false to read raw station pressure for basic evaluation
                float press_hpa = bmp085_get_pressure_hpa(&i2c_cfg, &bmp, false);
                LOG_INFO("  Station Pressure:   %.2f hPa", press_hpa);

                // Earth real-world atmospheric pressure sanity check (typically between 850 and 1080 hPa)
                if (press_hpa < 800.0f || press_hpa > 1150.0f)
                {
                    LOG_WARN("  [ALERT] Pressure value is outside realistic geographic boundaries.");
                }
                else
                {
                    LOG_INFO("  Sensor Data Status: [ VALID ]");
                }
            }
        }
    }

    // Final Status Report inside the frame
    if (subsystem_ok)
    {
        LOG_INFO("SUCCESS: BMP085 Subsystem is fully operational!");
    }
    else
    {
        LOG_ERROR("FAILURE: BMP085 Subsystem diagnostic failed!");
    }

    LOG_INFO("==================================================");
    return subsystem_ok;
}
bool BITE_Test_Communication_Subsystem(void)
{
    LOG_INFO("==================================================");
    LOG_INFO("BITE: Starting COMMUNICATION Subsystem Test...");
    LOG_INFO("==================================================");

    bool subsystem_ok = true;

    // ------------------------------------------------------------
    // MODULE 1: Wired PC Connection (UART)
    // ------------------------------------------------------------
    LOG_INFO("[MODULE 1] Verifying PC Telemetry Link (UART)...");
    
    if (!BITE_Test_UART_HAL())
    {
        LOG_ERROR("  [HAL FAULT] PC UART peripheral is misconfigured or dead!");
        subsystem_ok = false;
    }
    else
    {
        LOG_INFO("  PC UART Interface:  [ OK ]");
    }

    // ------------------------------------------------------------
    // MODULE 2: Wireless Transport Stack (Wi-Fi & UDP)
    // ------------------------------------------------------------
    if (subsystem_ok)
    {
        LOG_INFO("[MODULE 2] Verifying Wireless Transport Stack...");

        // Pobieramy bezpieczną strukturę pośrednią z warstwy comm
        comm_diag_t comm_diag = comm_get_diagnostics();

        // Dekodujemy precyzyjny stan etapu inicjalizacji z enuma warstwy transportu
        switch (comm_diag.raw_transport.init_status)
        {
            case TRANSPORT_STATUS_UNINITIALIZED:
                LOG_ERROR("  [FAULT] Transport layer was never initialized!");
                subsystem_ok = false;
                break;

            case TRANSPORT_STATUS_ERROR_CYW43:
                LOG_ERROR("  [FAULT] CYW43 Wi-Fi controller architecture initialization failed!");
                subsystem_ok = false;
                break;

            case TRANSPORT_STATUS_ERROR_PCB_ALLOC:
                LOG_ERROR("  [FAULT] lwIP UDP Protocol Control Block allocation failed! Out of RAM pools.");
                subsystem_ok = false;
                break;

            case TRANSPORT_STATUS_ERROR_BIND:
                LOG_ERROR("  [FAULT] UDP socket binding to port 5005 failed!");
                subsystem_ok = false;
                break;

            case TRANSPORT_STATUS_OK:
                LOG_INFO("  Radio Hardware:     [ INITIALIZED ]");
                
                // Weryfikacja logicznego stanu interfejsu sieciowego AP
                if (!comm_diag.raw_transport.media_active)
                {
                    LOG_ERROR("  [FAULT] Access Point interface is inactive (Netif Down)!");
                    subsystem_ok = false;
                }
                else
                {
                    LOG_INFO("  Wi-Fi Access Point:  [ BROADCASTING (PICO_NET) ]");
                }

                if (!comm_diag.raw_transport.socket_bound)
                {
                    LOG_ERROR("  [FAULT] UDP Socket inconsistency detected inside transport layer!");
                    subsystem_ok = false;
                }
                else
                {
                    LOG_INFO("  UDP Socket Status:   [ BOUND TO PORT 5005 ]");
                    LOG_INFO("  Current TX Sequence: %u packets sent", comm_diag.last_tx_seq);
                }
                break;
                
            default:
                LOG_ERROR("  [FAULT] Unknown transport layer status code encountered!");
                subsystem_ok = false;
                break;
        }
    }

    // ------------------------------------------------------------
    // FINAL SUBSYSTEM EVALUATION
    // ------------------------------------------------------------
    if (subsystem_ok)
    {
        LOG_INFO("SUCCESS: Communication Subsystem is fully operational!");
    }
    else
    {
        LOG_ERROR("FAILURE: Communication Subsystem diagnostic failed!");
    }

    LOG_INFO("==================================================");
    return subsystem_ok;
}

bool BITE_Run_All_Tests(void)
{
    printf("\n==================================================\n");
    printf("   BITE: STARTING GLOBAL HARDWARE DIAGNOSTICS     \n");
    printf("==================================================\n");

    bool system_status = true;
    bool comm_stat, sonar_stat, bmp_stat, ds_stat, hdc_stat, gps_stat, ph_stat;
    
    comm_stat = BITE_Test_Communication_Subsystem();
    sonar_stat = BITE_Test_Sonar_Subsystem();
    bmp_stat = BITE_Test_BMP085_Subsystem();
    ds_stat = BITE_Test_DS18B20_Subsystem();
    hdc_stat = BITE_Test_HDC2080_Subsystem();
    gps_stat = BITE_Test_GPS_Subsystem();
    ph_stat = BITE_Test_PH_Subsystem();

    system_status = comm_stat && sonar_stat && bmp_stat && ds_stat && hdc_stat && gps_stat && ph_stat;
    // Globalna ocena stanu zdrowia urządzenia przed wypłynięciem
    if(system_status)
    {
        printf("\n>>> GLOBAL BITE RESULT: SUCCESS (All systems operational) <<<\n");
    }
    else
    {
        printf("\n>>> GLOBAL BITE RESULT: CRITICAL FAULT (Startup aborted) <<<\n");
    }

    printf("==================================================\n\n");
    return system_status;
}
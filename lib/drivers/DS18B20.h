#pragma once

#include "onewire_hal.h"
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

float ds18b20_read_temp();

typedef struct {
    bool presence_detected;   ///< True if the sensor responded to the OneWire reset pulse
    bool crc_valid;           ///< True if the scratchpad read matched the computed CRC8
    bool power_error_85c;     ///< True if sensor is stuck at power-on default value (+85.0 *C)
    uint8_t raw_scratchpad[9];///< Copy of the raw data array for deep inspection
} ds18b20_diag_t;

/** Performs operational and protocol validation for the DS18B20 temperature sensor. */
ds18b20_diag_t ds18b20_get_diagnostics(void);

#ifdef __cplusplus
}
#endif

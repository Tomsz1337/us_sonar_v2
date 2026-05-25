#pragma once

#include "hardware/pio.h"
#include "onewire.pio.h"
#include "hardware/clocks.h"
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

int onewire_init(PIO pio, uint pin);
bool onewire_reset();
void onewire_write_byte(uint8_t byte);
uint32_t onewire_read_byte();
uint32_t onewire_crc8(const uint32_t *data, size_t len);

typedef struct {
    bool pio_enabled;         ///< True if the state machine for OneWire is running
    bool pin_mux_correct;     ///< True if the data pin is correctly assigned to PIO
    bool line_idle_high;      ///< True if the bus is high at idle (verifies pull-up resistor)
    uint32_t program_counter; ///< Current instruction address of the OneWire SM
} onewire_diag_t;

/** Retrieves diagnostics for the OneWire bus. */
onewire_diag_t onewire_get_diagnostics(void);

#ifdef __cplusplus
}
#endif

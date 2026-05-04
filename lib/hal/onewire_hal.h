#pragma once

#include "hardware/pio.h"
#include "onewire.pio.h"
#include "hardware/clocks.h"
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/// Initiazlie PIO program
void onewire_init(PIO pio, uint pin);
bool onewire_reset();
void onewire_write_byte(uint8_t byte);
uint8_t onewire_read_byte();
uint8_t onewire_crc8(const uint8_t *data, size_t len);

#ifdef __cplusplus
}
#endif

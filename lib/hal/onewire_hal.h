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

#ifdef __cplusplus
}
#endif

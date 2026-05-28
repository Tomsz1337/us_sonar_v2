#pragma once

#include "hardware/pio.h"
#include "pulse_gen.pio.h"
#include "hardware/clocks.h"
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/// Configuration struct for pulse generator PIO state machine
typedef struct {
    PIO pio;    ///< PIO instance (pio0/pio1)
    uint sm;    ///< State machine number(0-3)
    uint32_t freqHz;
    uint pin;
    uint32_t nPulses;
}pulse_gen_cfg_t;


void pulse_gen_program_init(pulse_gen_cfg_t *pg_cfg);
void pulse_gen_start(pulse_gen_cfg_t *pg_cfg);

typedef struct {
    bool is_enabled;          ///< True if the specific state machine is currently running
    bool pin_mux_correct;     ///< True if the target pin is assigned to the PIO peripheral
    uint32_t program_counter; ///< Current instruction address (PC) of the state machine
    bool pio_clock_enabled;   ///< True if the clock generator for this PIO instance is active
} pulse_gen_diag_t;

/** Retrieves diagnostic and runtime status data for the configured PIO state machine. */
pulse_gen_diag_t pio_hal_get_diagnostics(const pulse_gen_cfg_t *pg_cfg);

#ifdef __cplusplus
}
#endif

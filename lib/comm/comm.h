#ifndef COMM_H
#define COMM_H

#include <stdint.h>
#include <stdbool.h>
#include "proto.h"
#include "transport.h"

extern volatile cmd_id_t cmd;
void comm_init(void);
void comm_rx(uint8_t *data, uint16_t len);
void comm_send_ack(uint8_t cmd_id);
void comm_send_sensor(uint16_t *data, uint16_t count);
void comm_send_sonar(uint16_t *data, uint16_t count);
void comm_send_gps(uint16_t *data, uint16_t count);
cmd_id_t comm_get_cmd(void);
void comm_clear_cmd(void);

typedef struct {
    bool transport_ok;              ///< Aggregated status (true if everything below is working)
    uint16_t last_tx_seq;           ///< Current TX sequence counter from comm.c
    transport_diag_t raw_transport; ///< Raw status fields retrieved from transport layer
} comm_diag_t;

/** Retrieves physical and structural runtime status of the communication layers. */
comm_diag_t comm_get_diagnostics(void);

#endif
#ifndef TRANSPORT_H
#define TRANSPORT_H

#include <stdint.h>
#include <stdbool.h>

typedef void (*transport_rx_cb_t)(uint8_t *data, uint16_t len);

void transport_init(void);
void transport_send(uint8_t *data, uint16_t len);
void transport_set_rx_callback(transport_rx_cb_t cb);

typedef enum {
    TRANSPORT_STATUS_UNINITIALIZED = 0,
    TRANSPORT_STATUS_OK,
    TRANSPORT_STATUS_ERROR_CYW43,    ///< cyw43_arch_init failed
    TRANSPORT_STATUS_ERROR_PCB_ALLOC, ///< udp_new failed
    TRANSPORT_STATUS_ERROR_BIND       ///< udp_bind failed
} transport_status_t;

typedef struct {
    transport_status_t init_status;  ///< Precise initialization result state
    bool media_active;               ///< True if Access Point interface is up and broadcasting
    bool socket_bound;               ///< True if UDP PCB is successfully allocated and bound
} transport_diag_t;

/** Evaluates the local hardware and socket status within the transport layer. */
transport_diag_t transport_get_diagnostics(void);

#endif
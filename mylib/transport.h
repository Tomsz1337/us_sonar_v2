#ifndef TRANSPORT_H
#define TRANSPORT_H

#include <stdint.h>

typedef void (*transport_rx_cb_t)(uint8_t *data, uint16_t len);

void transport_init(void);
void transport_send(uint8_t *data, uint16_t len);
void transport_set_rx_callback(transport_rx_cb_t cb);

#endif
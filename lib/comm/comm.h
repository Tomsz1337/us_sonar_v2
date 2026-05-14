#ifndef COMM_H
#define COMM_H

#include <stdint.h>
#include "proto.h"
extern volatile cmd_id_t cmd;
void comm_init(void);
void comm_rx(uint8_t *data, uint16_t len);
void comm_send_ack(uint8_t cmd_id);
void comm_send_sensor(uint16_t *data, uint16_t count);
void comm_send_sonar(uint16_t *data, uint16_t count);
void comm_send_gps(uint16_t *data, uint16_t count);
cmd_id_t comm_get_cmd(void);
void comm_clear_cmd(void);

#endif
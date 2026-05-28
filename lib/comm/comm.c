#include "comm.h"
#include <string.h>
#include <stdio.h>
#include <stdbool.h>

static volatile cmd_id_t current_cmd = CMD_NONE;
static uint16_t seq_tx = 0;

void comm_init(void)
{
    transport_init();
    transport_set_rx_callback(comm_rx);
}

void comm_rx(uint8_t *data, uint16_t len)
{
    if (len < PROTO_HEADER_SIZE) return;

    proto_header_t *hdr = (proto_header_t*)data;

    if (hdr->len + PROTO_HEADER_SIZE > len) return;

    if (hdr->type == PKT_CMD)
    {
        //printf("[RX CMD] id=%u\r\n", hdr->id);
        cmd = (cmd_id_t)hdr->id;
    }
}

void comm_send_ack(uint8_t cmd_id)
{
    uint8_t buffer[32];
    proto_header_t *hdr = (proto_header_t*)buffer;

    proto_build_header(hdr, PKT_ACK, cmd_id, seq_tx++, 0);
    transport_send(buffer, PROTO_HEADER_SIZE);
}

void comm_send_sensor(uint16_t *data, uint16_t count)
{
    uint8_t buffer[64];
    uint16_t payload_len = count * sizeof(uint16_t);
    if (payload_len > (sizeof(buffer) - PROTO_HEADER_SIZE))
    {
        printf("ERROR: payload too large\r\n");
        return;
    }
    proto_header_t *hdr = (proto_header_t*)buffer;

    memcpy(buffer + PROTO_HEADER_SIZE, data, payload_len);
    proto_build_header(hdr, PKT_SENSOR, 0, seq_tx++, payload_len);

    transport_send(buffer, PROTO_HEADER_SIZE + payload_len);
}

void comm_send_gps(uint16_t *data, uint16_t count)
{
    uint8_t buffer[64];
    uint16_t payload_len = count * sizeof(uint16_t);
    if (payload_len > (sizeof(buffer) - PROTO_HEADER_SIZE))
    {
        printf("ERROR: payload too large\r\n");
        return;
    }
    proto_header_t *hdr = (proto_header_t*)buffer;

    memcpy(buffer + PROTO_HEADER_SIZE, data, payload_len);
    proto_build_header(hdr, PKT_GPS, 0, seq_tx++, payload_len);

    transport_send(buffer, PROTO_HEADER_SIZE + payload_len);
}

void comm_send_sonar(uint16_t *data, uint16_t count)
{
    uint8_t buffer[2048];
    uint16_t payload_len = count * sizeof(uint16_t);
    if (payload_len > (sizeof(buffer) - PROTO_HEADER_SIZE))
    {
        printf("ERROR: payload too large\r\n");
        return;
    }
    proto_header_t *hdr = (proto_header_t*)buffer;

    memcpy(buffer + PROTO_HEADER_SIZE, data, payload_len);
    proto_build_header(hdr, PKT_SONAR, 0, seq_tx++, payload_len);
    transport_send(buffer, PROTO_HEADER_SIZE + payload_len);
}
cmd_id_t comm_get_cmd(void)
{
    return current_cmd;
}
void comm_clear_cmd(void)
{
    current_cmd = CMD_NONE;
}

comm_diag_t comm_get_diagnostics(void)
{
    comm_diag_t diag = {0};

    diag.raw_transport = transport_get_diagnostics();
    
    if (diag.raw_transport.init_status == TRANSPORT_STATUS_OK && 
        diag.raw_transport.media_active && 
        diag.raw_transport.socket_bound)
    {
        diag.transport_ok = true;
    }
    else
    {
        diag.transport_ok = false;
    }

    diag.last_tx_seq = seq_tx;

    return diag;
}

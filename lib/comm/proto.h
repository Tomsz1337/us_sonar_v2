#ifndef PROTO_H
#define PROTO_H

#include <stdint.h>

#define PROTO_MAX_PAYLOAD 512  

// =========================
// PACKET TYPES
// =========================
typedef enum {
    PKT_CMD     = 1,
    PKT_ACK     = 2,
    PKT_SENSOR  = 3,
    PKT_SONAR   = 4,
    PKT_GPS     = 5
} pkt_type_t;

// =========================
// COMMAND IDS
// =========================
typedef enum {
    CMD_NONE   = 0,
    CMD_RDY    = 1,
    CMD_SENSOR = 2,
    CMD_US     = 3,
    CMD_STOP   = 4
} cmd_id_t;

// =========================
// HEADER (NO PADDING)
// =========================
#pragma pack(push, 1)
typedef struct {
    uint8_t  type;   // pkt_type_t
    uint8_t  id;     // cmd_id_t 
    uint16_t seq;    // sequence counter
    uint16_t len;    // payload length in bytes
} proto_header_t;
#pragma pack(pop)

// =========================
// FULL PACKET
// =========================
typedef struct {
    proto_header_t header;
    uint8_t payload[PROTO_MAX_PAYLOAD];
} proto_packet_t;

// =========================
// SIZE MACROS
// =========================
#define PROTO_HEADER_SIZE sizeof(proto_header_t)
#define PROTO_PACKET_SIZE(pkt) (PROTO_HEADER_SIZE + (pkt)->header.len)

// =========================
// API
// =========================
static inline void proto_build_header(proto_header_t *hdr, uint8_t type,uint8_t id,uint16_t seq, uint16_t len)
{
    hdr->type = type;
    hdr->id   = id;
    hdr->seq  = seq;
    hdr->len  = len;
}

#endif // PROTO_H
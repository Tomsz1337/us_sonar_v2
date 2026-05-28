#include "transport.h"
#include "pico/cyw43_arch.h"
#include "lwip/udp.h"
#include "lwip/pbuf.h"
#include "lwip/ip_addr.h"
#include <string.h>
#include <stdio.h>

#define UDP_PORT 5005
#define AP_SSID "PICO_NET"
#define WIFI_PASSWORD "test1234"

static struct udp_pcb *pcb;
static ip_addr_t remote_ip;
static uint16_t remote_port;
static transport_rx_cb_t rx_callback = NULL;
static transport_status_t current_status = TRANSPORT_STATUS_UNINITIALIZED;

static void udp_rx(void *arg, struct udp_pcb *pcb, struct pbuf *p, const ip_addr_t *addr, u16_t port)
{
    if(!p) return;
    remote_ip = *addr;
    remote_port = port;
    if(rx_callback)
    {
        rx_callback((uint8_t*)p->payload, p->len);
    }
    pbuf_free(p);
}

void transport_init()
{
    if (cyw43_arch_init()) 
    {
        current_status = TRANSPORT_STATUS_ERROR_CYW43;
        return;
    }
    cyw43_arch_enable_ap_mode(AP_SSID, WIFI_PASSWORD, CYW43_AUTH_WPA2_AES_PSK);

    pcb = udp_new();
    if(!pcb)
    {
        current_status = TRANSPORT_STATUS_ERROR_PCB_ALLOC;
        return;
    }
    err_t err = udp_bind(pcb, IP_ADDR_ANY, UDP_PORT);
    if (err != ERR_OK)
    {
        current_status = TRANSPORT_STATUS_ERROR_BIND;
        return;
    }
    udp_recv(pcb, udp_rx, NULL);
    current_status = TRANSPORT_STATUS_OK;
    return;
}

void transport_set_rx_callback(transport_rx_cb_t cb)
{
    rx_callback = cb;
}

void transport_send(uint8_t *data, uint16_t len)
{
    if (remote_port == 0) return;

    struct pbuf *p = pbuf_alloc(PBUF_TRANSPORT, len, PBUF_RAM);
    if (!p) return;

    memcpy(p->payload, data, len);

    udp_sendto(pcb, p, &remote_ip, remote_port);
    //printf("UDP SEND: %d bytes\r\n", len);
    pbuf_free(p);
}

transport_diag_t transport_get_diagnostics(void)
{
    transport_diag_t diag = {0};

    diag.init_status = current_status;
    
    struct netif *ap_netif = &cyw43_state.netif[CYW43_ITF_AP];
    if (current_status == TRANSPORT_STATUS_OK && netif_is_up(ap_netif))
    {
        diag.media_active = true;
    }
    else
    {
        diag.media_active = false;
    }

    if (pcb != NULL)
    {
        diag.socket_bound = true;
    }
    else
    {
        diag.socket_bound = false;
    }

    return diag;
}
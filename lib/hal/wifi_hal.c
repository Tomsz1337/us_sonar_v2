#include "wifi_hal.h"
#include "pico/cyw43_arch.h"
#include <stdio.h>

int wifi_init_ap()
{
    if(cyw43_arch_init())
    {
        printf("WiFi init failed\n");
        return -1;
    }
    cyw43_arch_enable_ap_mode(SSID, PASSWORD, CYW43_AUTH_WPA2_AES_PSK);
    return 0;
}
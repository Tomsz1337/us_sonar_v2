#include "NEO6M.h"
#include <string.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "pico/time.h"

static char line_buf[128];
static int idx = 0;

static uart_inst_t *gps_uart;
static gps_data_t current_gps_data = {.is_fixed = false, .altitude = 0, .latitude = 0, .longitude = 0};

static bool dollar_detected = false;

int gps_driver_init(uart_inst_t *uart_inst) 
{
    gps_uart = uart_inst;
    memset(&current_gps_data, 0, sizeof(gps_data_t));

    uint64_t start_time = time_us_64();
    uint64_t last_print = 0;
    printf("Searching for satellites (10s timeout)...\n");

    while(!current_gps_data.is_fixed)
    {
        if(time_us_64() - start_time > 10000000ULL) 
        {
            printf("GPS init failed: Timeout reached!\n");
            return -1;
        }
        gps_driver_process();

        uint64_t now = time_us_64();
        if(now - last_print > 1000000ULL) 
        {
            printf("Still searching...\n");
            last_print = now;
        }
    }
    printf("GPS fixed\n");
    return 0;
}

static float nmea_to_decimal(float nmea_coord, char direction) 
{
    if(nmea_coord == 0) return 0.0f;
    int degrees = (int)(nmea_coord / 100);
    float minutes = nmea_coord - (degrees * 100);
    float decimal = degrees + (minutes / 60.0f);
    if (direction == 'S' || direction == 'W') decimal *= -1.0f;
    return decimal;
}

void parse_nmea_gprmc(char *line, gps_data_t *out) 
{
    if(strncmp(line, "$GPRMC", 6) != 0) return;

    int field_index = 0;
    char *token;
    char *rest = line;

    while((token = strsep(&rest, ",")) != NULL) 
    {
        switch (field_index) 
        {
            case 1: 
                if(strlen(token) >= 6)
                {
                    int time = atoi(token);
                    out->hour = time / 10000;
                    out->minute = (time % 10000) / 100;
                    out->second = time % 100;
                }
                break;
            case 2: 
                out->valid = (token[0] == 'A');
                break;
            case 3:
                out->latitude = atof(token);
                break;
            case 4: 
                out->lat_dir = token[0];
                break;
            case 5: 
                out->longitude = atof(token);
                break;
            case 6: 
                out->lon_dir = token[0];
                break;
            case 7: 
                out->speed_kmh = atof(token) * 1.852f; 
                break;
        }
        field_index++;
    }
    if(out->valid) 
    {
        out->latitude = nmea_to_decimal(out->latitude, out->lat_dir);
        out->longitude = nmea_to_decimal(out->longitude, out->lon_dir);
    }
}

void parse_nmea_gpgga(char *line, gps_data_t *out) 
{
    if(strncmp(line, "$GPGGA", 6) != 0) return;

    int field_index = 0;
    char *token;
    char *rest = line;

    while((token = strsep(&rest, ",")) != NULL) 
    {
        switch(field_index) 
        {
            case 6: 
                out->is_fixed = (atoi(token) > 0);
                break;
            case 7: 
                out->satellites = atoi(token);
                break;
            case 9: 
                out->altitude = atof(token);
                break;
        }
        field_index++;
    }
}

void gps_driver_process(void) 
{
    while(uart_hal_is_readable(gps_uart)) 
    {
        char c = (char)uart_hal_getc(gps_uart);

        if (c == '$') 
        { 
            idx = 0;    
            line_buf[idx++] = c;
            dollar_detected = true;
        } 
        else if(c == '\n' || c == '\r') 
        {
            if (idx > 0) 
            {
                line_buf[idx] = '\0';
                
                if(strncmp(line_buf, "$GPGGA", 6) == 0) 
                {
                    char *p = line_buf;
                    for (int i = 0; i < 6 && p != NULL; i++) p = strchr(p + 1, ',');
                    
                    if(p && *(p + 1) != ',') 
                    {
                        int quality = *(p + 1) - '0'; 
                        current_gps_data.is_fixed = (quality > 0);
                    }
                    parse_nmea_gpgga(line_buf, &current_gps_data);
                }
                else if(strncmp(line_buf, "$GPRMC", 6) == 0) 
                {
                    parse_nmea_gprmc(line_buf, &current_gps_data);
                }
                idx = 0;
            }
        } 
        else if(idx < sizeof(line_buf) - 1) 
        {
            line_buf[idx++] = c;
        }
        else 
        {
            idx = 0;
        }
    }
}
float gps_get_altitude()
{
    return current_gps_data.altitude;
}

float gps_get_latitude()
{
    return current_gps_data.latitude;
}
float gps_get_longitude()
{
    return current_gps_data.longitude;
}

gps_diag_t gps_driver_get_diagnostics(void)
{
    gps_diag_t diag;

    diag.uart_data_received = dollar_detected;
    diag.is_fixed = current_gps_data.is_fixed;
    diag.satellites = current_gps_data.satellites;
    diag.valid_rmc = current_gps_data.valid;

    dollar_detected = false;

    return diag;
}
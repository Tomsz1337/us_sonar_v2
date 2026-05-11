#include "NEO6M.h"
#include <string.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

static char line_buf[128];
static int idx = 0;
static char msg_buf[128];
static int buf_pos = 0;
static bool data_ready = false;
static uart_inst_t *gps_uart;

void gps_driver_init(uart_config_t *uart_inst) {
    gps_uart = uart_inst->inst;
}

float nmea_to_decimal(float nmea_coord, char direction) 
{
    int degrees = (int)(nmea_coord / 100);
    float minutes = nmea_coord - (degrees * 100);
    float decimal = degrees + (minutes / 60.0f);
    if (direction == 'S' || direction == 'W') decimal *= -1;
    return decimal;
}

void parse_nmea_sentence(char *line) {
    if (strncmp(line, "$GPRMC", 6) == 0) {
        char status;
        float raw_lat, raw_lon, raw_speed;
        char lat_dir, lon_dir;
        int time_raw;

        // Przykładowy sscanf dla GPRMC: $GPRMC,083559.00,A,4717.11437,N,00833.91522,E,0.004,77.52,091202,,,A*57
        int parsed = sscanf(line, "$GPRMC,%d.00,%c,%f,%c,%f,%c,%f", 
                            &time_raw, &status, &raw_lat, &lat_dir, &raw_lon, &lon_dir, &raw_speed);

        if (parsed >= 7) {
            last_data.has_fix = (status == 'A');
            if (last_data.has_fix) {
                last_data.latitude = nmea_to_decimal(raw_lat, lat_dir);
                last_data.longitude = nmea_to_decimal(raw_lon, lon_dir);
                last_data.speed = raw_speed * 1.852f; // Konwersja węzłów na km/h
            }
            last_data.hour = time_raw / 10000;
            last_data.minute = (time_raw % 10000) / 100;
            last_data.second = time_raw % 100;
            data_ready = true;
        }
    }
}

void neo6m_data_process(void) 
{
    while(uart_hal_is_readable(gps_uart)) 
    {
        char c = uart_hal_getc(gps_uart);
        
        if(c == '\n' || c == '\r') 
        {
            line_buf[idx] = '\0';
            if(idx > 0) 
            {
                parse_nmea(line_buf); 
            }
            idx = 0;
        } 
        else if(idx < sizeof(line_buf) - 1) 
        {
            line_buf[idx++] = c;
        }
    }
}

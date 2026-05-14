#ifndef NEO6M_H
#define NEO6M_H

#include "uart_hal.h"

typedef struct {
    int hour, minute, second;
    float latitude;
    float longitude;
    float speed_kmh;
    float altitude; 
    char lat_dir;
    char lon_dir;  
    int satellites;   
    bool is_fixed;
    bool valid;
} gps_data_t;

int gps_driver_init(uart_inst_t *uart_inst);
void gps_driver_process(void); 
float gps_get_altitude();
float gps_get_latitude();
float gps_get_longitude();
#endif
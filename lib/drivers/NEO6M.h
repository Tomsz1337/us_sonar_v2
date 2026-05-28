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

typedef struct {
    bool uart_data_received;  ///< True if any NMEA characters are flowing into the buffer
    bool is_fixed;            ///< True if GPS has a valid 2D/3D positional fix
    int satellites;           ///< Number of satellites currently tracked
    bool valid_rmc;           ///< True if GPRMC sentence confirms data is valid ('A')
} gps_diag_t;

/** Retrieves the current internal parser and connectivity status of the GPS module. */
gps_diag_t gps_driver_get_diagnostics(void);

#endif
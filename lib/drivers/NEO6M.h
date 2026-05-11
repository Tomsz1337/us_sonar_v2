#ifndef NEO6M_H
#define NEO6M_H

#include "uart_hal.h"

typedef struct {
    float lat;
    float lon;
    bool fix;
    // ... reszta pól
} gps_result_t;

void neo6m_data_process(void); 
bool gps_get_latest(gps_result_t *res);

#endif
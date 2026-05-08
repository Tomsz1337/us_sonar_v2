#include "DS18B20.h"
#include "pico/stdlib.h"

#include <stdio.h>

#define SKIP_ROM        0xCC
#define CONVERT_T       0x44
#define READ_SCRATCHPAD 0xBE

float ds18b20_read_temp()
{
    uint8_t data[9];

    if(!onewire_reset()) {return -999.0f;}

    onewire_write_byte(SKIP_ROM);
    onewire_write_byte(CONVERT_T);
    sleep_ms(750);
    onewire_reset();
    onewire_write_byte(SKIP_ROM);
    onewire_write_byte(READ_SCRATCHPAD);

    for(int i = 0; i < 9; i++)
    {
        data[i] = onewire_read_byte();
    }
    printf("Dane z DS18B20: ");
    for(int i = 0; i < 9; i++) {
        printf("0x%02X ", data[i]); 
    }
    uint8_t computed_crc = onewire_crc8(data, 8);
    printf("| CRC obliczone: 0x%02X, w danych: 0x%02X\n", computed_crc, data[8]);

    if(computed_crc != data[8]) { return -888.0f; }

    int16_t raw = (data[1] << 8) | data[0];
    return (float)raw / 16.0f;
}
#include "DS18B20.h"
#include "pico/stdlib.h"

#define SKIP_ROM        0xCC
#define CONVERT_T       0x44
#define READ_SCRATCHPAD 0xBE

float ds18b20_read_temp()
{
    uint32_t data[9];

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
    uint32_t computed_crc = onewire_crc8(data, 8);
    if(computed_crc != data[8]) {return -888.0f;}
    uint32_t raw = (data[1] << 8) | data[0];
    return (float)raw / 16.0f;
}

ds18b20_diag_t ds18b20_get_diagnostics(void)
{
    ds18b20_diag_t diag = {0};
    uint32_t data[9] = {0};

    // 1. Check if sensor responds to physical reset pulse
    if (!onewire_reset())
    {
        diag.presence_detected = false;
        return diag;
    }
    
    diag.presence_detected = true;

    // 2. Read the current contents of the scratchpad memory
    onewire_write_byte(SKIP_ROM);
    onewire_write_byte(READ_SCRATCHPAD);

    for (int i = 0; i < 9; i++)
    {
        data[i] = onewire_read_byte();
        diag.raw_scratchpad[i] = (uint8_t)data[i];
    }

    // 3. Verify data integrity via CRC8
    uint32_t computed_crc = onewire_crc8(data, 8);
    if (computed_crc == data[8])
    {
        diag.crc_valid = true;
    }
    else
    {
        diag.crc_valid = false;
    }

    // 4. Check for the infamous +85 *C power-on reset state.
    // Bytes 0 and 1 store the temperature. 0x0550 represents exactly +85.0 *C.
    // If we read this outside of a warm room, it usually means the conversion 
    // command didn't get enough current (parasitic power fault) or failed.
    uint32_t raw_temp = (data[1] << 8) | data[0];
    if (raw_temp == 0x0550)
    {
        diag.power_error_85c = true;
    }
    else
    {
        diag.power_error_85c = false;
    }

    return diag;
}
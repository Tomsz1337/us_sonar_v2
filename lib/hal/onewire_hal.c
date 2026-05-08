#include "onewire_hal.h"

#include "pico/stdlib.h"

static PIO pio;
static int offset;
static int sm;

int onewire_init(PIO pio_inst, uint pin) {
    pio = pio_inst;
    float div = (float)clock_get_hz(clk_sys) / 500000; // 500kHz
    
    offset = pio_add_program(pio, &onewire_program);
    sm = pio_claim_unused_sm(pio, true);
    
    pio_sm_config c = onewire_program_get_default_config(offset);
    
    // Konfiguracja sprzętowa pinu
    pio_gpio_init(pio, pin);
    gpio_pull_up(pin);
    
    // TO JEST KLUCZOWE: Wartość wyjściowa to 0. 
    // Tylko zmiana kierunku (pindir) będzie zmieniać stan linii.
    pio_sm_set_pins_with_mask(pio, sm, 0, (1u << pin));
    pio_sm_set_pindirs_with_mask(pio, sm, 0, (1u << pin));
    
    sm_config_set_sideset_pins(&c, pin);
    sm_config_set_in_pins(&c, pin);
    sm_config_set_clkdiv(&c, div);
    
    // LSB First (true), no autopush/pull (false)
    sm_config_set_out_shift(&c, true, false, 8); 
    sm_config_set_in_shift(&c, true, false, 8);  

    pio_sm_init(pio, sm, offset, &c);
    pio_sm_set_enabled(pio, sm, true);
    return 0;
}

static inline void program_jmp(uint label_offset)
{
    pio_sm_exec(pio, sm, pio_encode_jmp(offset + label_offset));
}

bool onewire_reset()
{
    pio_sm_clear_fifos(pio, sm);
    program_jmp(onewire_offset_reset);
    uint32_t presence = pio_sm_get_blocking(pio, sm);
    return (presence == 0);
}

// void onewire_write_byte(uint8_t byte) {
//     // Skaczemy do procedury wysyłania całego bajtu (tylko raz!)
//     program_jmp(onewire_offset_write_byte);
//     // Wrzucamy bajt do FIFO - PIO samo wyśle 8 bitów
//     pio_sm_put_blocking(pio, sm, byte);
//     // Czekamy chwilę, aż PIO skończy wysyłać (8 bitów * ok 80us = 640us)
//     sleep_us(800); 
// }
void onewire_write_byte(uint8_t byte) {
    for (int i = 0; i < 8; i++) {
        gpio_set_dir(15, GPIO_OUT);
        gpio_put(15, 0);
        if (byte & (1 << i)) {
            sleep_us(2);  // Krótki impuls dla '1'
            gpio_set_dir(15, GPIO_IN);
            sleep_us(60);
        } else {
            sleep_us(60); // Długi impuls dla '0'
            gpio_set_dir(15, GPIO_IN);
            sleep_us(10);
        }
        sleep_us(5); // Recovery
    }
}
uint8_t onewire_read_byte() {
    uint8_t byte = 0;
    // Skaczemy do procedury czytania bitu (tylko raz przed pętlą!)
    program_jmp(onewire_offset_read_bit);
    
    for(int i = 0; i < 8; i++) {
        // PIO jest w pętli read_bit, więc po prostu czekamy na 8 wyników
        if(pio_sm_get_blocking(pio, sm)) {
            byte |= (1 << i);
        }
    }
    return byte;
}

uint8_t onewire_crc8(const uint8_t *data, size_t len) 
{
    uint8_t crc = 0;
    for (size_t i = 0; i < len; i++) 
    {
        uint8_t inbyte = data[i];
        for (uint8_t j = 0; j < 8; j++) 
        {
            uint8_t mix = (crc ^ inbyte) & 0x01;
            crc >>= 1;
            if (mix) {crc ^= 0x8C;}
            inbyte >>= 1;
        }
    }
    return crc;
}
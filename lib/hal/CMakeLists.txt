add_library(hal
    spi_hal.c
    i2c_hal.c
    adc_dma_hal.c
    pulse_gen.c
    onewire_hal.c
    uart_hal.c
)

pico_generate_pio_header(hal ${CMAKE_CURRENT_LIST_DIR}/pulse_gen.pio)
pico_generate_pio_header(hal ${CMAKE_CURRENT_LIST_DIR}/onewire.pio)

target_include_directories(hal PUBLIC ${CMAKE_CURRENT_LIST_DIR})

target_link_libraries(hal PUBLIC
    pico_stdlib
    hardware_spi
    hardware_i2c
    hardware_adc
    hardware_dma
    hardware_pio
    hardware_uart
)
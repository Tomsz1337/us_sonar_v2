add_library(hal
    spi_hal.c
    i2c_hal.c
    adc_dma_hal.c
    wifi_hal.c
    pulse_gen.c
)

target_compile_definitions(hal PRIVATE PICO_CYW43_ARCH_POLL)
pico_generate_pio_header(hal ${CMAKE_CURRENT_LIST_DIR}/pulse_gen.pio)

target_include_directories(hal PUBLIC ${CMAKE_CURRENT_LIST_DIR})

target_link_libraries(hal PUBLIC
    pico_stdlib
    hardware_spi
    hardware_i2c
    hardware_adc
    hardware_dma
    pico_cyw43_arch_lwip_poll
)
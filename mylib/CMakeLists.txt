add_library(mylib STATIC
    ${CMAKE_CURRENT_LIST_DIR}/TUSS4470.c
    ${CMAKE_CURRENT_LIST_DIR}/BMP085.c
    ${CMAKE_CURRENT_LIST_DIR}/HDC2080.c
    ${CMAKE_CURRENT_LIST_DIR}/spi_hal.c
    ${CMAKE_CURRENT_LIST_DIR}/pulse_gen.c
    ${CMAKE_CURRENT_LIST_DIR}/pulse_gen.pio
    ${CMAKE_CURRENT_LIST_DIR}/comm.c
    ${CMAKE_CURRENT_LIST_DIR}/transport_udp.c
)
target_compile_definitions(us_sonar_v2 PRIVATE PICO_CYW43_ARCH_POLL)
pico_generate_pio_header(mylib ${CMAKE_CURRENT_LIST_DIR}/pulse_gen.pio)

target_include_directories(mylib PUBLIC ${CMAKE_CURRENT_LIST_DIR})

target_link_libraries(mylib
    pico_stdlib
    pico_cyw43_arch_lwip_poll
    pico_time
    hardware_pio
    hardware_spi
    hardware_irq
    hardware_timer
    hardware_pwm
    hardware_clocks
    hardware_adc
    hardware_i2c
)

target_compile_definitions(mylib PRIVATE RP2040)
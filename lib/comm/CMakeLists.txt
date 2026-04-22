add_library(comm
    comm.c
    transport_udp.c
)

target_include_directories(comm PUBLIC ${CMAKE_CURRENT_LIST_DIR})

target_link_libraries(comm PUBLIC
    pico_stdlib
    pico_cyw43_arch_lwip_poll
)
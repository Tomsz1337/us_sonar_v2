add_library(drivers
    TUSS4470.c
    BMP085.c
    HDC2080.c
    DS18B20.c
    SEN0161.c
    NEO6M.c
)

target_include_directories(hal PUBLIC ${CMAKE_CURRENT_LIST_DIR})

target_link_libraries(drivers PUBLIC hal)
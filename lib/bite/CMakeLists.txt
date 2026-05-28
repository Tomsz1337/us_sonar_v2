add_library(bite STATIC
    bite.c
)

target_include_directories(bite PUBLIC ${CMAKE_CURRENT_LIST_DIR})

target_link_libraries(bite PUBLIC 
    pico_stdlib 
    comm
    drivers
    hal
)


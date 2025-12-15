cmake_minimum_required(VERSION 3.13)
# == DO NOT EDIT THE FOLLOWING LINES for the Raspberry Pi Pico VS Code Extension to work ==
if(WIN32)
    set(USERHOME $ENV{USERPROFILE})
else()
    set(USERHOME $ENV{HOME})
endif()
set(sdkVersion 2.2.0)
set(toolchainVersion 14_2_Rel1)
set(picotoolVersion 2.2.0-a4)
set(picoVscode ${USERHOME}/.pico-sdk/cmake/pico-vscode.cmake)
if (EXISTS ${picoVscode})
    include(${picoVscode})
endif()
# ====================================================================================
set(PICO_BOARD pico CACHE STRING "Board type")

# Change your executable name to something creative!
set(NAME PIO_I2C_Interfaces) # <-- Name your project/executable here!

include(pico_sdk_import.cmake)

# Gooey boilerplate
project(${NAME} C CXX ASM)
set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)

# Initialize the SDK
pico_sdk_init()

# 1 Create an INTERFACE library aggregating all the common parts of the application
add_library(common_stuff INTERFACE)

# Add your source files
#add_executable(singleton.cpp)
#    jdBlink1.cpp # <-- Add source files here!
#)

#pico_generate_pio_header(${NAME} ${CMAKE_CURRENT_LIST_DIR}/lib/As5600/i2c.pio)

pico_generate_pio_header(common_stuff ${CMAKE_CURRENT_LIST_DIR}/i2c.pio)

target_sources(common_stuff INTERFACE
        ${CMAKE_CURRENT_LIST_DIR}/${NAME}.cpp
        #i2c_bus_scan.hpp
        pio_i2c.c
        pio_i2c.h
        )

target_link_libraries(common_stuff INTERFACE 
        pico_stdlib 
        hardware_pio
        )

add_executable(${NAME})
target_link_libraries(${NAME} common_stuff)

pico_add_extra_outputs(${NAME})

# add url via pico_set_program_url
#example_auto_set_url(pio_i2c_bus_scan)


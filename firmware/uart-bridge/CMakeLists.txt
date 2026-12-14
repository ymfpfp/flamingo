# SPDX-License-Identifier: MIT
cmake_minimum_required(VERSION 3.17)

if(NOT PICO_SDK_PATH AND DEFINED ENV{PICO_SDK_PATH})
    set(PICO_SDK_PATH "$ENV{PICO_SDK_PATH}")
endif()
if(NOT EXISTS "${PICO_SDK_PATH}/pico_sdk_init.cmake")
    message(FATAL_ERROR "Set PICO_SDK_PATH to an existing Pico SDK checkout.")
endif()
include("${PICO_SDK_PATH}/pico_sdk_init.cmake")

project(flamingo_uart_bridge C CXX ASM)
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
pico_sdk_init()

add_executable(uart_bridge uart-bridge.c usb-descriptors.c)
target_include_directories(uart_bridge PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(uart_bridge hardware_flash pico_multicore pico_status_led
                      pico_stdlib tinyusb_device)
pico_set_program_name(uart_bridge "Flamingo buffered UART bridge")
pico_set_program_version(uart_bridge "1.0")
pico_enable_stdio_uart(uart_bridge 0)
pico_enable_stdio_usb(uart_bridge 0)
pico_add_extra_outputs(uart_bridge)

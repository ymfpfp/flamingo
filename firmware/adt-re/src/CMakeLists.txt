cmake_minimum_required(VERSION 3.16)
project(pdx_readable_source C)

add_library(pdx_reconstruction STATIC
    main.c
    startup.c
    board.c
    configuration.c
    connection.c
    controller.c
    flash.c
    gpio.c
    uart.c
    memory.c
)
target_include_directories(pdx_reconstruction PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_compile_features(pdx_reconstruction PUBLIC c_std_11)
if(CMAKE_C_COMPILER_ID MATCHES "Clang|GNU")
    target_compile_options(pdx_reconstruction PRIVATE -Wall -Wextra -Werror)
endif()

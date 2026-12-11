cmake_minimum_required(VERSION 3.16)
project(api_monitor C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)

add_executable(api_monitor
        src/main.c
        src/event.c
        src/archive.c
        src/buffer.c)

if(NOT MSVC)
    target_compile_options(api_monitor PRIVATE -Wall -Wextra)
endif()

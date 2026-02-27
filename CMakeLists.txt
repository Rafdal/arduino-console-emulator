cmake_minimum_required(VERSION 3.20)

project(arduino_console_emulator LANGUAGES CXX)

list(APPEND CMAKE_MODULE_PATH "${PROJECT_SOURCE_DIR}/cmake")
include(ArduinoPcStub)

option(ARDUINO_USE_PC_STUB "Include the desktop Arduino compatibility shim" OFF)
option(ARDUINO_EMU_BUILD_CONSOLE "Build the interactive console harness" ON)

if (ARDUINO_EMU_BUILD_CONSOLE AND NOT ARDUINO_USE_PC_STUB)
    message(FATAL_ERROR "arduino_console_emulator requires ARDUINO_USE_PC_STUB=ON")
endif()

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(Threads REQUIRED)

add_library(library_under_test STATIC
    src/LibUnderTest.cpp
)

target_include_directories(library_under_test
    PUBLIC
        ${PROJECT_SOURCE_DIR}/src
)

target_compile_features(library_under_test PUBLIC cxx_std_17)

if (MSVC)
    target_compile_options(library_under_test PRIVATE /W4 /permissive-)
else()
    target_compile_options(library_under_test PRIVATE -Wall -Wextra -pedantic)
endif()


if (ARDUINO_USE_PC_STUB)
    add_arduino_pc_stub(
        TARGET_NAME arduino_pc_stub
        ROOT_DIR ${PROJECT_SOURCE_DIR}/pc-arduino-stub
    )

    link_arduino_pc_stub(
        TARGET library_under_test
        STUB_TARGET arduino_pc_stub
        VISIBILITY PUBLIC
    )
else()
    message(STATUS "ARDUINO_USE_PC_STUB=OFF - make sure your toolchain provides <Arduino.h>")
endif()

if (ARDUINO_EMU_BUILD_CONSOLE)
    add_executable(arduino_console_emulator
        tests/arduino_console_emulator.cpp
        tests/arduino_console_emulator_runner.cpp
    )

    target_link_libraries(arduino_console_emulator PRIVATE library_under_test Threads::Threads)

    if (MSVC)
        target_compile_options(arduino_console_emulator PRIVATE /W4 /permissive-)
    else()
        target_compile_options(arduino_console_emulator PRIVATE -Wall -Wextra -pedantic)
    endif()
endif()

cmake_minimum_required(VERSION 3.20)

project(chip8 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

find_package(SDL3 QUIET)

if(NOT SDL3_FOUND)
    message(STATUS "SDL3 not found. Downloading SDL3...")

    FetchContent_Declare(
        SDL3
        GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
        GIT_TAG release-3.2.0
    )

    FetchContent_MakeAvailable(SDL3)
endif()

add_executable(chip8
    src/main.cpp
    src/Chip8.cpp
    src/SDLApp.cpp
    src/Debugger.cpp
    src/Disassembler.cpp
)

target_include_directories(chip8 PRIVATE
    ${CMAKE_SOURCE_DIR}/include
)

target_link_libraries(chip8 PRIVATE SDL3::SDL3)

if(MSVC)
    target_compile_options(chip8 PRIVATE /W4)
else()
    target_compile_options(chip8 PRIVATE
        -Wall
        -Wextra
        -Wpedantic
    )
endif()
cmake_minimum_required(VERSION 3.20)

project(chip8 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)


# SDL3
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


# GoogleTest
FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG v1.17.0
)

FetchContent_MakeAvailable(googletest)


# Core library
add_library(chip8_core
    src/Chip8.cpp
    src/Debugger.cpp
    src/Disassembler.cpp
)

target_include_directories(chip8_core PUBLIC
    ${PROJECT_SOURCE_DIR}/include
)


# Main executable
add_executable(chip8
    src/main.cpp
    src/SDLApp.cpp
)

target_link_libraries(chip8 PRIVATE
    chip8_core
    SDL3::SDL3
)


# Copy SDL3.dll next to executable
add_custom_command(TARGET chip8 POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_FILE:SDL3::SDL3>
        $<TARGET_FILE_DIR:chip8>
)


# Tests
enable_testing()

add_executable(chip8_tests
    "tests/Chip8Tests.cpp"
)

target_link_libraries(chip8_tests PRIVATE
    chip8_core
    GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(chip8_tests)


# Warnings
if(MSVC)
    target_compile_options(chip8 PRIVATE /W4)
    target_compile_options(chip8_core PRIVATE /W4)
    target_compile_options(chip8_tests PRIVATE /W4)
else()
    target_compile_options(chip8 PRIVATE
        -Wall
        -Wextra
        -Wpedantic
    )

    target_compile_options(chip8_core PRIVATE
        -Wall
        -Wextra
        -Wpedantic
    )

    target_compile_options(chip8_tests PRIVATE
        -Wall
        -Wextra
        -Wpedantic
    )
endif()
cmake_minimum_required(VERSION 3.10)

# Project Name and Version
project(SSE2Wrapper VERSION 1.0 LANGUAGES CXX)

# Specify the C++ standard
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Target Windows XP
# Using MultiThreaded runtime to link against the older msvcrt.lib instead of the Universal CRT (UCRT)
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded")

# Define Win32 APIs for XP and avoid modern C++ features that require UCRT
# Correct flag for MSVC to use the legacy CRT
add_definitions(-D_WIN32_WINNT=0x0501)
add_definitions(-D_WIN32_WINNT_MS_VER=0x0501)
add_definitions(-D_CRT_USE_MS_CRT)

# Ensure 32-bit architecture for Windows XP compatibility
if(WIN32)
    set(CMAKE_GENERATOR_PLATFORM "Win32")
endif()

# Include directories
include_directories(include)

# Source files
set(SOURCES
    src/main.cpp
    src/core/core.cpp
    src/loader/loader.cpp
    src/translator/translator.cpp
    src/arch/arch.cpp
)

# Executable
add_executable(sse2_wrapper ${SOURCES})

# Use target_link_options to specify architecture and subsystem correctly_
# This avoids the issue where /MACHINE:X86 and /SUBSYSTEM:CONSOLE are mashed together_
target_link_options(sse2_wrapper PRIVATE "/MACHINE:X86" "/SUBSYSTEM:CONSOLE")

# Add a test runner executable
# We'll create a separate library for core components so that test_runner can link against it.
add_library(sse2_core_lib STATIC src/core/core.cpp src/loader/loader.cpp src/translator/translator.cpp src/arch/arch.cpp)

add_executable(test_runner src/test_runner.cpp)
target_link_libraries(test_runner sse2_core_lib kernel32 user32)

# Add any necessary system libraries for Windows
if(WIN32)
    # Link against kernel32, user32, and msvcrt
    target_link_libraries(sse2_wrapper kernel32 user32 msvcrt)
endif()

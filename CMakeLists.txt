cmake_minimum_required(VERSION 3.10)

# Project Name and Version
project(SSE2Wrapper VERSION 1.0 LANGUAGES CXX)

# Specify the C++ standard
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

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

# Add a test runner executable
# We'll create a separate library for core components so that test_runner can link against it.
add_library(sse2_core_lib STATIC src/core/core.cpp src/loader/loader.cpp src/translator/translator.cpp src/arch/arch.cpp)

add_executable(test_runner src/test_runner.cpp)
target_link_libraries(test_runner sse2_core_lib kernel32 user32)

# Add any necessary system libraries for Windows
if(WIN32)
    target_link_libraries(sse2_wrapper kernel32 user32)
endif()

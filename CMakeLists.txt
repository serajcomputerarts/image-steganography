cmake_minimum_required(VERSION 3.10)
project(ImageSteganography VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(${PROJECT_SOURCE_DIR}/include)

set(SOURCES
    src/main.cpp
    src/ImageSteganography.cpp
    src/CommandLineInterface.cpp
)

add_executable(stego ${SOURCES})

if(MSVC)
    target_compile_options(stego PRIVATE /W4)
else()
    target_compile_options(stego PRIVATE -Wall -Wextra -Wpedantic)
endif()

install(TARGETS stego DESTINATION bin)

cmake_minimum_required(VERSION 3.20)

project(upaboy LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(SDL3 REQUIRED)

add_executable(upaboy
    src/apu.cpp
    src/bus.cpp
    src/cpu.cpp
    src/cpu_ops.cpp
    src/gb.cpp
    src/main.cpp
    src/ppu.cpp
)

target_include_directories(upaboy PRIVATE
    include
)

target_link_libraries(upaboy PRIVATE SDL3::SDL3)

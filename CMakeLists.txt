cmake_minimum_required(VERSION 3.20)

project(p1_project C)

set(CMAKE_C_STANDARD 11)

add_executable(p1_project
        src/main.c
        src/SIR.c
        src/network.c
        src/simulation.c
        src/utils.c
)

target_include_directories(p1_project PRIVATE include)
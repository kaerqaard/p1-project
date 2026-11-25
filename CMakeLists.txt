cmake_minimum_required(VERSION 3.20)

project(p1_project C)

set(CMAKE_C_STANDARD 11)

add_executable(p1_project
        src/main.c
        test/sir_test.c
        src/network.c
        src/simulation.c
        src/utils.c
        src/SIR.c
        include/SIR.h
        include/simulation.h
        src/sir_graph.c
        include/sir_graph.h
)

target_include_directories(p1_project PRIVATE include)

find_package(raylib REQUIRED)
target_link_libraries(p1_project PRIVATE raylib)
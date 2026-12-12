cmake_minimum_required(VERSION 3.20)

project(p1_project C)

set(CMAKE_C_STANDARD 11)
include(cmake/mtest.cmake)
add_executable(p1_project
        src/main.c
        src/network.c
        include/network.h
        src/parameters.c
        include/parameters.h
        src/simulation.c
        include/simulation.h
        src/sir_graph.c
        include/sir_graph.h
        src/interface.c
        include/interface.h
)

target_include_directories(p1_project PRIVATE include)

include(FetchContent)

FetchContent_Declare(
        raylib
        URL https://github.com/raysan5/raylib/archive/refs/tags/5.5.tar.gz
)

set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(raylib)

target_link_libraries(p1_project PRIVATE raylib)
enable_testing()
add_subdirectory(test)

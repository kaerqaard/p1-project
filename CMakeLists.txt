cmake_minimum_required(VERSION 4.3)
project(p1_project C)

set(CMAKE_C_STANDARD 11)

add_executable(p1_project src/main.c
        src/SIR.c)

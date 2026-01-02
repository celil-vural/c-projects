cmake_minimum_required(VERSION 4.1)
project(benchmark C)

set(CMAKE_C_STANDARD 11)

add_executable(benchmark main.c
        utils.c
        utils.h
        metrics.c
        metrics.h
        benchmarks.c
        benchmarks.h)

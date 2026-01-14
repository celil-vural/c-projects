cmake_minimum_required(VERSION 4.1)
project(imageviewer C)

set(CMAKE_C_STANDARD 11)

add_executable(iv iv.c utils.c ppm.c png.c)

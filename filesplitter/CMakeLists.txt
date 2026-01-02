cmake_minimum_required(VERSION 4.1)
project(filesplitter C)

set(CMAKE_C_STANDARD 11)

add_library(filesplitter STATIC filesplitter.c)

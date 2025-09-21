cmake_minimum_required(VERSION 3.20)
project(MatirxGraph)
include_directories(matrixGraph)
add_library(Matrix STATIC matrixGraph.c)

add_executable(matrixgraph main.c)

target_include_directories(Matrix PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries(matrixgraph Matrix)
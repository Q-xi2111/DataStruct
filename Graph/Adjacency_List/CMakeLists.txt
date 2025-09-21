cmake_minimum_required(VERSION 3.20)
project(adjacency)

add_library(adjacency_list adjacencyList.c)

target_include_directories(adjacency_list PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

add_executable(adjacency main.c adjacencyList.c)
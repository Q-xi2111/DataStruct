cmake_minimum_required(VERSION 3.20)
project(Topologicsort)


add_library(Toposort STATIC Topologicsort.c)

target_include_directories(Toposort PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

add_executable(Topologicsort Topologicsort.c main.c)

target_link_libraries(Topologicsort adjacency_list )

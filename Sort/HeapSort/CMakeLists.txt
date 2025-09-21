cmake_minimum_required(VERSION 3.20)
project(heapsort)

add_executable(heapsort heap_sort.c main.c)

target_link_libraries(heapsort testframe)


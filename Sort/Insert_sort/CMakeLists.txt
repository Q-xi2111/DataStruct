cmake_minimum_required(VERSION 3.20)
project(Insertsort)

add_executable(insertsort insert_sort.c main.c)

target_link_libraries(insertsort testframe)
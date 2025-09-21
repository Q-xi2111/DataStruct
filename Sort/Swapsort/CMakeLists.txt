cmake_minimum_required(VERSION 3.20)
project(Swapsort)

add_executable(swapsort Swapsort.c main.c)

target_link_libraries(swapsort testframe)
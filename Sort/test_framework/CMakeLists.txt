cmake_minimum_required(VERSION 3.20)
project(TestFrame)

add_library(testframe STATIC test_framework.c)

target_include_directories(testframe PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})


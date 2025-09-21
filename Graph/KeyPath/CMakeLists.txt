cmake_minimum_required(VERSION 3.20)

project(Keypath)

include_directories(Keypath) 
add_executable(keypath keypath.c main.c)


target_link_libraries(keypath adjacency_list)
target_link_libraries(keypath Toposort)










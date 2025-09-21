cmake_minimum_required(VERSION 3.20)
project(Mintree)

include_directories(MinTree) 



add_executable(Min_Tree kruskal.c main.c Kruskal.h prim.c)





target_link_libraries(Min_Tree Matrix)





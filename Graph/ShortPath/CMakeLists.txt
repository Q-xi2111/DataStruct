project(Shortpath)

include_directories(ShortPath) 
add_executable(short_path Dijkstra.c main.c)

target_link_libraries(short_path Matrix)
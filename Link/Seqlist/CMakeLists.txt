project(SortMake)
aux_source_directory(. SRC_CUR)
add_executable(sort ${SRC_CUR})
include_directories(output)
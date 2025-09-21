project(SortMake)
aux_source_directory(. source_paths)
add_executable(xc ${source_paths} )
include_directories(LINKLIST_HEADER)
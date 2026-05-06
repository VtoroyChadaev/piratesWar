add_subdirectory(Mission)
add_subdirectory(Controllers)

add_executable(program "main.cpp")
target_link_libraries(program parse_lib mission_lib)

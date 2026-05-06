add_compile_options(--coverage)
add_link_options(--coverage -lgtest -lgmock)

add_executable(table_tests "TableTests.cpp")

add_executable(mission_tests "MissionTests.cpp")
target_link_libraries(mission_tests mission_lib)

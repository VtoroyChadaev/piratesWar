cmake_minimum_required(VERSION 3.30)
project(oop_lab1 LANGUAGES CXX)

execute_process(
  COMMAND pwd
  OUTPUT_VARIABLE WORK_DIR
  OUTPUT_STRIP_TRAILING_WHITESPACE
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wpedantic")
set(nlohmann_json_DIR "./nlohmann-json_x64-linux/share/nlohmann_json")

find_package(nlohmann_json REQUIRED)

add_subdirectory(MultiThreadTests)
add_subdirectory(src)
add_subdirectory(tests)


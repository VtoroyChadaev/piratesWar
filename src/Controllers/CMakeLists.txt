add_library(parse_lib load_from_json.cpp)
target_include_directories(parse_lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries(parse_lib PUBLIC nlohmann_json::nlohmann_json)


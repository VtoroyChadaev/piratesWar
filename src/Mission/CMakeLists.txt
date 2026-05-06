add_library(escort_lib escort_service.cpp)
target_include_directories(escort_lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

add_library(pirates_lib pirates_service.cpp)
target_include_directories(pirates_lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

add_library(mission_lib mission.cpp)
target_include_directories(mission_lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries(mission_lib PUBLIC escort_lib pirates_lib)


message(STATUS "Build libProject01")

add_library(Project01 HelloWorld.cc)

target_include_directories(Project01 PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

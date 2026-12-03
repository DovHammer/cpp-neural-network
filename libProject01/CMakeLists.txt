message(STATUS "Build libProject01")

add_library(Project01 LinearLayer.cc Layer.cc Matrix.cc Vector.cc HelloWorld.cc)

target_include_directories(Project01 PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

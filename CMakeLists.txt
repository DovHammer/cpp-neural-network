

cmake_minimum_required(VERSION 3.15)
project (PHY277Project01)
enable_testing()

# Subdirectories
add_subdirectory(libProject01)
add_subdirectory(tests)


add_test(NAME TestMainXor COMMAND mainXor)
add_executable(mainXor mainXor.cc)

target_link_libraries(mainXor Project01)

add_executable(main main.cpp)
target_link_libraries(main Project01)

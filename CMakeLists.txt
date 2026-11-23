cmake_minimum_required(VERSION 3.15)
project (PHY277Project01)
enable_testing()

add_test(NAME TestMainXor COMMAND mainXor)
add_executable(mainXor mainXor.cc)

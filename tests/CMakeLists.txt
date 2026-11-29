#Build the tests
message(STATUS "Building the tests")

#Tests vector
add_test(NAME vectorTest COMMAND vectorTest)
add_executable(vectorTest vectorTest.cc)
target_link_libraries(vectorTest Project01)

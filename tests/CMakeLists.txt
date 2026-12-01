#Build the tests
message(STATUS "Building the tests")

#Tests vector
add_test(NAME vectorTest COMMAND vectorTest)
add_executable(vectorTest vectorTest.cc)
target_link_libraries(vectorTest Project01)

#Test Matrix
add_test(NAME matrixTest COMMAND matrixTest)
add_executable(matrixTest matrixTest.cc)
target_link_libraries(matrixTest Project01)

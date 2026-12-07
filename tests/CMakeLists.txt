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

#Test Layer
add_test(NAME layerTest COMMAND layerTest)
add_executable(layerTest layerTest.cc)
target_link_libraries(layerTest Project01)

#Test Linear Layer
add_test(NAME linearLayerTest COMMAND linearLayerTest)
add_executable(linearLayerTest linearLayerTest.cc)
target_link_libraries(linearLayerTest Project01)

#Test Loss Functions
add_test(NAME lossFunctionTest COMMAND lossFunctionTest)
add_executable(lossFunctionTest lossFunctionTest.cc)
target_link_libraries(lossFunctionTest Project01)

#Test Neural Network
add_test(NAME neuralNetworkTest COMMAND neuralNetworkTest)
add_executable(neuralNetworkTest neuralNetworkTest.cc)
target_link_libraries(neuralNetworkTest Project01)

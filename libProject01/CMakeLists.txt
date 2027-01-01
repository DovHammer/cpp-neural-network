message(STATUS "Build libProject01")

add_library(Project01 NeuralNetwork.cc LossFunction.cc LinearLayer.cc Layer.cc Matrix.cc Vector.cc HelloWorld.cc Data.cc)

target_include_directories(Project01 PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

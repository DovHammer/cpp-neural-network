#include <iostream>
#include <random>
#include <cmath>
#include "LinearLayer.hh"


//Constructor
LinearLayer::LinearLayer(int inputs, int outputs, int seed){
    //Weights have dimension outputsXinputs
    this->weights = Matrix(outputs,inputs);
    this->biases = Vector(outputs);

    //Initialize with random numbers from -1 to 1
    std::ranlux48 prng(seed);
    double limit = std::sqrt(6.0/inputs);
    std::uniform_real_distribution<double> uniform(-limit, limit);

    for(int r = 0; r< outputs; ++r){
        this->biases(r) = uniform(prng);
        for (int c = 0; c<inputs; ++c){
            this->weights(r,c) = uniform(prng);
        }
    }

}

//Getters

Matrix& LinearLayer::GetWeights(){
    return this->weights;
}

Vector& LinearLayer::GetBiases(){
    return this->biases;
}

//Forward Pass 

Vector& LinearLayer::PropagateForward(Vector& in){
    inputResponse = in;
    //Multiply by weights
    outputResponse = MatrixTimesVector(weights, inputResponse);
    //Bias the result
    outputResponse = VectorAddition(outputResponse, biases);
    return outputResponse;
}

//Backward Pass
Vector& LinearLayer::PropagateBackward( Vector& gradChain, double learningRate){
    downstreamGradient = gradChain;

    layerGradient = TransposeTimesVector(weights, downstreamGradient);

    //Update weights and biases
    for (int r = 0; r<weights.Rows(); ++r){

        biases(r) = biases(r) - learningRate*downstreamGradient(r);
        for (int c = 0; c<weights.Cols(); ++c){
            weights(r,c) = weights(r,c) - learningRate*downstreamGradient(r) * inputResponse(c);
        }
    }
    return layerGradient;
}

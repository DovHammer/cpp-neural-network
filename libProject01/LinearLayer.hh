#pragma once
#include <iostream>
#include "Layer.hh"
#include "Matrix.hh"
#include "Vector.hh"

//Linear layer class for fully connected layer 

class LinearLayer : public Layer{

    protected:
        Matrix weights; //matrix of weights
        Vector biases;  //matrix of biases

    public:
        LinearLayer() = default;
        ~LinearLayer() = default;

        LinearLayer(int inputs, int outputs, int seed); // declare with dimension and seed for random initialization of weights/biases
        Vector& PropagateForward(Vector& in) override;
        Vector& PropagateBackward(Vector& gradChain, double learningRate) override;

        //Methods
        Matrix& GetWeights(); //access the weights
        Vector& GetBiases(); //access the biases
};

#pragma once
#include <iostream>
#include <vector>
#include <memory>
#include "Layer.hh"
#include "LossFunction.hh"
#include "Matrix.hh"
#include "Vector.hh"
#include "LinearLayer.hh"

class NeuralNetwork {
    private:
        std::vector<std::shared_ptr<Layer>> layers; //a list of pointers to the layers (also records the order)
        std::shared_ptr<LossFunction> loss;
        void PropagateBackward(Vector& Gradient, double rate);
    
    public:
        //default construction and destruction
        NeuralNetwork() = default;
        ~NeuralNetwork() = default;

        //Methods

        void AddLayer(Layer* layer){
            this->layers.push_back(std::shared_ptr<Layer>(layer)); //Pushes a new layer onto layers. User constructs the pointer but subsumed by NN. 
        }
        
        void SetLoss(LossFunction* loss)  { 
            this->loss = std::shared_ptr<LossFunction>(loss) ; //Can take bare pointer. NN subsumes it. 
        } 
        
        Vector Predict(Vector& in); //Maps in by the function defined by the network
        double Train(std::vector<std::vector<double>>& examples, std::vector<std::vector<double>>& truth, int epochs, double rate); 
        std::shared_ptr<Layer> GetLayer(int i); //for testing
};


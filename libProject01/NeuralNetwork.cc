#include <iostream>
#include "NeuralNetwork.hh"

std::shared_ptr<Layer> NeuralNetwork::GetLayer(int i){
    return this->layers[i];
}

Vector NeuralNetwork::Predict(Vector& input){
    Vector result = input; // do not change the original input vector
    //Passes the input through each layer and updates
    for (int i = 0; i< this->layers.size(); ++i){
        result = this->layers[i]->PropagateForward(result); // 
    }
    return result;
}

void NeuralNetwork::PropagateBackward(Vector& gradient, double rate){
    //Backprops through the network
    for (int b = this->layers.size()-1; b>=0; --b){
        gradient = this->layers[b]->PropagateBackward(gradient,rate);
    }
}

//Iterate over examples
double NeuralNetwork::Train(std::vector<std::vector<double>>& examples, std::vector<std::vector<double>>& truth, int epochs, double rate){
    double avgLoss = 0.0;

    for (int epoch = 0; epoch<epochs; ++epoch){
        avgLoss = 0.0;// avg loss set to zero for each epoch

        for (int i = 0; i<examples.size(); ++i) { 
            //Turns an example/truth into Vectors
            Vector input = MakeVector(examples[i]);
            Vector expected = MakeVector(truth[i]);

            Vector predicted = this->Predict(input);
            avgLoss  = avgLoss + this->loss->Evaluate(expected, predicted);
            Vector Gradient = this->loss->Gradient(expected, predicted);

            this->PropagateBackward(Gradient, rate); 
        }
        avgLoss = avgLoss / examples.size();

    }
    return avgLoss;
}


#include <iostream>
#include <vector>
#include <cmath>
#include <random>
#include "NeuralNetwork.hh"

int main(void){
    /////////////////////////// Data Set Creation ////////////////////////////
    Matrix weights(2,2);
    weights (0,0) = 0.0; weights(0,1) = 1.0; weights(1,0) = 1.0; weights(1,1) = 0.0;
    Vector biases(2); biases(0) = 0.0; biases(1) = 0.0;

    Sigmoid sigmoid;
    std::ranlux48 prng(12345);
    std::uniform_real_distribution<double> unif(-1.0,1.0);

    std::vector<std::vector<double>> examples; std::vector<std::vector<double>> truth;
    //creating examples and truth randomly
    for (int i = 0; i <20; ++i){
        Vector in(2);
        in(0) = unif(prng); in(1) = unif(prng);
        examples.push_back({in(0), in(1)});
        Vector out = MatrixTimesVector(weights,in);
        Vector sum = VectorAddition(out, biases);
        out = sigmoid.PropagateForward(sum);
        truth.push_back({out(0), out(1)});
        }

   /////////////////////////////// Build Network////////////////////////////////
   NeuralNetwork NN;
   NN.SetLoss(new LeastSquares);
   NN.AddLayer(new LinearLayer(2,2,54321));
   NN.AddLayer(new Sigmoid);
   //Train the network
   NN.Train(examples,truth,10000,0.01);

   //////////////////////////// Check //////////////////////////////////////////
   //
   LinearLayer& layer = dynamic_cast<LinearLayer&>(*NN.GetLayer(0));
   Matrix layerWeight = layer.GetWeights();
   std::cout<< weights(0,0) << " " << layerWeight(0,0)<< std::endl;
   std::cout<< weights(0,1) << " " << layerWeight(0,1) << std::endl;
   std::cout<< weights(1,0) << " " << layerWeight(1,0) << std::endl;
   std::cout << weights(1,1) << " " << layerWeight(1,1) << std::endl;
   if (std::abs(weights(0,0) - layerWeight(0,0)) > 1e-4) return 1;
   if (std::abs(weights(0,1) - layerWeight(0,1)) > 1e-4) return 1;
   if (std::abs(weights(1,0) - layerWeight(1,0)) >1e-4) return 1;
   if (std::abs(weights(1,1) - layerWeight(1,1)) > 1e-4) return 1;

   return 0;
}

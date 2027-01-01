#include <iostream>
#include <vector>
#include "NeuralNetwork.hh"
#include "LinearLayer.hh"
#include "LossFunction.hh"
#include "HelloWorld.hh"
#include "Vector.hh"
#include "Data.hpp"

int main(void){

	
    ///Data Set
    Data trainX = LoadImages("data/train-images-idx3-ubyte");
    Data trainY = LoadLabels("data/train-labels-idx1-ubyte");
    Data testX = LoadImages("data/t10k-images-idx3-ubyte");
    Data testY = LoadLabels("data/t10k-labels-idx1-ubyte");

    ///////////////// Network 

    int seed = 54321;
    NeuralNetwork network;

    

    network.AddLayer(new LinearLayer(784,128,seed++)); 
    network.AddLayer(new ReLU(0.01)); //Use ReLU for internal layers
    network.AddLayer(new LinearLayer(128,10,seed++));
    network.AddLayer(new Softmax());
    network.SetLoss(new CategoricalCrossEntropy); 

    ////////////////// Training

    for (int e = 0; e < 10; ++e){


        double loss = network.Train(trainX, trainY, 1, 0.01);

        int correct = 0;
        for (size_t i = 0; i < testX.size(); ++i){
            Vector in = MakeVector(testX[i]);
            Vector out = network.Predict(in);

            int best = 0;
            for (int k = 1; k < 10; ++k){
                if (out(k) > out(best)) best = k;
            }
            if (testY[i][best] == 1.0) ++correct;
        }
        std::cout << "epoch " << e+1 << " loss " << loss << " accuracy " << 100.0 * correct / testX.size() << "%\n";
    }

	return 0;

}

#include <iostream>
#include <vector>
#include "NeuralNetwork.hh"
#include "LinearLayer.hh"
#include "LossFunction.hh"
#include "HelloWorld.hh"
#include "Vector.hh"

int main(void){
	HelloWorld();
	
    ///Data Set
    std::vector<std::vector<double>> inputs = {
        {0.0,0.0} , {0.0,1.0} , {1.0,0.0}, {1.0,1.0}
    };

    std::vector<std::vector<double>> truth = {
        {0.0}, {1.0}, {1.0} , {0.0} // typical truth table 
    };

    ///////////////// Network Decleration

    int seed = 54321;
    NeuralNetwork network;

    network.SetLoss(new BinaryCrossEntropy); //Use BCE for binary outputs

    network.AddLayer(new LinearLayer(2,3,seed++)); 
    network.AddLayer(new ReLU(0.01)); //Use ReLU for internal layers
    network.AddLayer(new LinearLayer(3,3,seed++));
    network.AddLayer(new ReLU(0.01));
    network.AddLayer(new LinearLayer(3,1,seed++));
    network.AddLayer(new Sigmoid); //To force 1 or 0

    ////////////////// Training

    std::cout<< "Beggining training: " << std::endl;
    double loss = 10.0;
    int trial = 0;

    for (int i = 0; i<100 and loss>0.001; ++i){
        loss = network.Train(inputs,truth, 10000, 0.01);
        trial = trial +1;
        std::cout << "Trial " << trial << " Epochs " << trial*10000 << " Loss " << loss << std::endl;
    }

    for (int i = 0; i<inputs.size(); ++i){
        Vector in = MakeVector(inputs[i]);
        Vector out = network.Predict(in);

        std::cout << "(" << inputs[i][0] << ", " << inputs[i][1] << ") -> " << out(0) << " vs. " << truth[i][0] << std::endl;
    }



	return 0;


}

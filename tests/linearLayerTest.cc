#include <iostream>
#include "LinearLayer.hh"


int main(){
    LinearLayer linear;
    //Constructor Test 
    LinearLayer layer(2,3,54321);

    //Dimension Check
    if (layer.GetWeights().Cols() != 2 ) return 1;
    if (layer.GetWeights().Rows() != 3) return 1;
    if (layer.GetBiases().size() != 3) return 1;

    //Weight/Bias Initialization Test (Not Zero)
    for(int i = 0; i<layer.GetWeights().Rows(); ++i){
        //bias check
        if(std::abs(layer.GetBiases()(i))<1e-8) return 1;
        //weight check
        for( int j = 0; j<layer.GetWeights().Cols(); ++j){
            if(std::abs(layer.GetWeights()(i,j)) < 1e-8) return 1;
        }
    }

    return 0;
}

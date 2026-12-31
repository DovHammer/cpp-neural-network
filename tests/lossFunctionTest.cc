#include <iostream>
#include <cmath>
#include "Vector.hh"
#include "LossFunction.hh"
//A few simple checks for the loss function to make sure its in the correct ballpark


int main(){
    
    //Mean Square Error check
    LeastSquares mse;
    Vector truth(1); truth(0) = 0.0;

    for(double r = -1.0; r<1.01; r += 0.1){
        Vector pred(1); pred(0) = r;
        double loss = mse.Evaluate(truth,pred);
        Vector grad = mse.Gradient(truth, pred);
        double expected = 0.0;

        for (int i = 0; i<truth.size(); ++i){
            double v = pred(i) - truth(i);
            //gradient check
            if (std::abs(grad(0) - 2.0*v) > 1e-6) return 1;
            expected = expected + v*v;
        }
        //Evaluate check
        if (std::abs(loss-expected) > 1e-6) return 1;
    }

    BinaryCrossEntropy bce;
    truth(0) = 1.0;
    Vector pred(1); pred(0) = 0.5;
    double loss = bce.Evaluate(truth, pred);
    Vector grad = bce.Gradient(truth,pred);
    std::cout << truth(0) << " " << pred(0) << " " << loss << " " << grad(0) << std::endl;
    //Evaluate check
    if (std::abs(loss-0.69) > 0.01) return 1;
    //Gradient Check
    if (std::abs(grad(0)+2.0) >0.1) return 1;

    CategoricalCrossEntropy cce;
    truth(0) = 1.0;
    pred(0) = 0.5;
    loss = cce.Evaluate(truth, pred);
    grad = cce.Gradient(truth,pred);
    std::cout << truth(0) << " " << pred(0) << " " << loss << " " << grad(0) << std::endl;
    //Evaluate check
    if (std::abs(loss-0.69) > 0.01) return 1;
    //Gradient Check
    if (std::abs(grad(0)+2.0) >0.1) return 1;

    return 0;
}


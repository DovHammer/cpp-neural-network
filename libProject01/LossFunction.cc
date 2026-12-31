#include <cmath>
#include <iostream>
#include "LossFunction.hh"
#include "Vector.hh"

double LeastSquares::Evaluate(Vector& T, Vector& P){
    double out = 0;
    //computes sum[(R_i_true - R_i_predicted)^2)]
    for (int i = 0; i<T.size() ; ++i){
        double dist = T(i)-P(i);
        out = out + dist*dist;
    }
    return out;
}

Vector LeastSquares::Gradient(Vector& T, Vector& P){
    Vector grad(T.size());
    //computes the derivative of above -2*true-predicted
    grad = VectorSubtraction(T,P);
    grad = VectorTimesScalar(grad,-2.0);
    return grad;
}

double BinaryCrossEntropy::Evaluate(Vector& T, Vector& P){
    double out = 0.0;
    //computes -1/N * sum[R_i_T * ln R_i_P + (1-R_i_T)*ln(1-R_i_P)
    for (int i = 0; i<T.size(); ++i){
        double p = P(i);
        const double tiny = 1e-16; //numeric protection
        if ( p > 1.0-tiny) p = 1.0 - tiny;
        double r = T(i) * std::log(p);
        r = r + (1.0-T(i))* std::log(1.0-p);
        out = out + r;
    }
    return -out/T.size();
}

Vector BinaryCrossEntropy::Gradient(Vector& T, Vector& P){
    Vector grad(T.size());
    //calculates the gradient, grad_i = [R_i_T - R_i_p/R_i_P*(1-R_i_P)]
    for (int i = 0; i <T.size(); ++i){
        double p = P(i);
        const double tiny = 1e-16;
        if (p<tiny) p = tiny;
        if (p> 1.0-tiny) p = 1.0-tiny;
        grad(i) = p-T(i);
        grad(i) = grad(i)/(p*(1.0-p));
    }
    return grad;
}

double CategoricalCrossEntropy::Evaluate(Vector& T, Vector& P){
    double out = 0.0;
    const double tiny = 1e-12;
    // - sum(T_i * ln P_i)
    for (int i =0; i < T.size(); ++i){
        double p = P(i);
        if (p<tiny) p = tiny;
        out -= T(i) * std::log(p);
    }
    return out;
}

Vector CategoricalCrossEntropy::Gradient(Vector &T, Vector &P){
    Vector grad(T.size());
    const double tiny = 1e-12;
    // dL/dPi = -T_i/P_i
    for (int i = 0; i < T.size(); ++i){
        double p = P(i);
        if (p<tiny) p = tiny;
        grad(i) = -T(i)/P(i);
    }
    return grad;
}
#pragma once
#include <iostream>
#include <vector>
#include "Vector.hh"

class LossFunction{
    public:
        LossFunction() = default; //default construction
        virtual ~LossFunction() = default; //default destruction
  
        virtual double Evaluate(Vector& T, Vector& P) {return 0.0;} //default, will be overriden
        virtual Vector Gradient(Vector& T, Vector& P) {return T;} //ditto
};

class LeastSquares : public LossFunction{
    public:
        LeastSquares() = default;
        ~LeastSquares() = default;

        double Evaluate(Vector& T, Vector& P) override;
        Vector Gradient(Vector& T, Vector& P) override;
};

class BinaryCrossEntropy : public LossFunction{
    public:
        BinaryCrossEntropy() = default;
        ~BinaryCrossEntropy() = default;

        double Evaluate(Vector& T, Vector& P) override;
        Vector Gradient(Vector& T, Vector& P) override;
};

class CategoricalCrossEntropy : public LossFunction{
    public:
    CategoricalCrossEntropy() = default;
    ~CategoricalCrossEntropy() = default;

    double Evaluate(Vector& T, Vector& P) override;
    Vector Gradient( Vector& T, Vector& P) override;
};
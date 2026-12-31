#pragma once
#include "Vector.hh"


#include <iostream>
#include <cmath>
#include <stdexcept>


class Layer{

	protected:
		//allows the child classes to have access
		Vector inputResponse; //numbers fed into the layer
		Vector outputResponse; //output of the transformation
		Vector layerGradient; //error from this layer
		Vector downstreamGradient; //error gradient from next layer (from backprop)

	public:
		//init default
		Layer() = default;
		virtual ~Layer() = default;//needed for base class so virtual
		//base class implementation. Each subclass will have its own implementation
		virtual Vector& PropagateForward(Vector& in) {return outputResponse;}
		virtual Vector& PropagateBackward(Vector& gradChain, double learningRate) { return layerGradient;}
};	

//Leaky ReLU subclass. A non-linear function which is max(ax,x) for some constant a. when a = 0 we get a standard ReLU.
class ReLU : public Layer {

	private:
		double alpha;
		double Func(double x);
		double Deriv(double x);
	public: 
		//construction of ReLU
		ReLU() { alpha = 0.0; } // without specification we choose the standard ReLU 
		~ReLU() = default;
		explicit ReLU(double a) { alpha = a;}

		Vector& PropagateForward(Vector& in) override;
		Vector& PropagateBackward(Vector& gradchain, double learningRate = 0.0) override;//no learning rate as there are no wieghts 
};

//Sigmid class. 1/(1+e^(-x)). Same as above but different function
class Sigmoid : public Layer{

	private:
		double alpha;
		double Func(double x);
		double Deriv(double x);
	public: 
		Sigmoid() { alpha = 0.0;}
		~Sigmoid() = default;
		explicit Sigmoid(double a) { alpha = a;}

		Vector& PropagateForward(Vector& in) override;
		Vector& PropagateBackward(Vector& gradchain, double learningRate =0.0) override ; 
};

class Softmax : public Layer{
	public:
		Vector& PropagateForward(Vector& in) override;
		Vector& PropagateBackward(Vector& gradchain, double learningRate = 0.0) override;
};




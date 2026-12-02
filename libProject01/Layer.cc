#include "Layer.hh"
#include <algorithm>

double ReLU::Func(double x){
	//preforms the ReLU function
	return std::max(alpha*x,x); 
}

double ReLU::Deriv(double x){
	//takes the deriv (2 obvious cases)
	if (x< 0.0) return alpha;
	return 1.0;
}

Vector& ReLU::PropagateForward(Vector& in){

	inputResponse = in;	//save for backprop
	outputResponse = in;

	for(int i = 0; i<in.size(); ++i){
		//puts the output of the relu in the output
		outputResponse(i) = Func(inputResponse(i));
	}
	return outputResponse;
}

Vector& ReLU::PropagateBackward(Vector& gd, double learningRate){

	downstreamGradient =gd; //Passed in the gradient from the next layer
	layerGradient = gd;
	for (int i = 0; i<gd.size() ; ++i){
		//preform chain rule
		layerGradient(i) = Deriv(inputResponse(i)) * layerGradient(i);
	}
	return layerGradient;
}



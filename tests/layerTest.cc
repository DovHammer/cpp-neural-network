#include <iostream>
#include <algorithm>
#include "Vector.hh"
#include "Layer.hh"

int main(void){
	
	//declaration test
	Layer layer;
	
	//ReLU Test

	ReLU relu(0.01); Vector relu_in(2); relu_in(0) = 2.0; relu_in(1) = -3.0;
	Vector relu_out = relu.PropagateForward(relu_in);
	//size check
	if (relu_out.size() != 2){
		std::cout<<"Fail: forward size wrong" << std::endl;
		return 1;
	}
	//value check
	for (int i = 0; i<relu_in.size(); ++i){
		double e = std::max(0.01*relu_in(i), relu_in(i));
		if(std::abs(relu_out(i) - e) >1e-6) {
			std::cout<<"Fail: Forward value wrong index " <<i << std::endl;
			return 1;
		}
	}
	//backprop
	Vector relu_grad = relu.PropagateBackward(relu_in, 0.01);
	if (relu_grad.size() != 2) {
		std::cout<< "Fail: Backword size wrong."<<std::endl;	
		return 1;//size check
	}
	for (int i = 0; i<relu_in.size(); ++i){
		double e = 1.0*relu_in(i);
		if(relu_in(i) < 0.0) e = 0.01*e;
		if(std::abs(e-relu_grad(i)) > 1e-6) {
			std::cout<<"Fail: Backward value wrong" << std::endl;	
			return 1;
		}
	}
	return 0;	
}


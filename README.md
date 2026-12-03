#Phy 277 Project01. Neural Network.

##Goal
The goal of this project is to implement an Xor gate using a nueral network. 


##Neural Network Design
The network is made up of a sequence of layers that take in input data, map it through the network, which is a composition of functions, and outputs a prediction.
An error function is used to measure how far the predicted data strays from some known data. 
The weights and biases (parameters of each layer) are adjusted proportional to the gradient they affect the error function.
The gradient is calculated through backpropogation, which uses the chain rule on each layer to calculate its individual share. 

##Class Designs

###Vector
The class is constructed by inputting a desired dimension for your vector (has a defualt constructor as well).
It stores the elements in a standard vector.
Methods: .size() outputs the size of the vector. One can input or access specific indices.
Operations:
InnerProduct, VectorAddition, VectorSubtraction, preform the dot product, addition, subtraction, respectivly, on two vectors of the same dimension.  VectorTimesScalar preforms scalar multiplication
Tests: Tested for size, initialization and access, and mathematical accuracy of the operations. 

###Matrix
The class is constructed by inputting two desired dimensions for you matrix (has a defualt constructor as well).
It stores the elements in a 1D vector.
Methods: .Rows() outputs the number of rows in the matrix. .Cols() outputs the number of columns. One can input or access specific indices.
Operations:
MatrixTimesVector: Takes in a matrix and vector as arguments and outputs their product as an object of class Vector.
TransposeTimesVector: Takes in a matrix and vector as arguments and outputs the product of the matrix transpose and vector as an object of class Vector.
Tests: Tested for proper dimensions, initialization and access, and mathematical accuracy of operations.

###Layer
Base class for other layer classes. Has a default constructor and virtual destructor.
Stores the input response, output response, layer gradient, and downstream gradient as Vector classes.
Methods: PropogateForward takes an input vector and returns the layers output response. PropagateBackward takes a downstream gradient and learning rate and returns the gradient for the upstream layer.
Tests: Tested for decleration.
###ReLU
A derived class of Layer. Acts as a (leaky) ReLU
The class is constructed by default as a standard ReLU or explicitly with a desired slope.
Methods: Func applies the function. Deriv calculates the derivative. Overrides propogatebackward and propogateforward. Uses the chain rule.
Tests: Tested for proper size and output of the gradient and ouput vectors. 
##Sigmoid 
A derived class of Layer.A logistic exponential.
The class is constructed by default. 
Methods: Func applies the logisitic exponential function. Deriv applies the derivative of the sigmoid. Uses the chain rule.
Tests: Tested for proper size and output of the function and gradient output vectors.
##Linear Layer
A derived class from layer. Fully connected layer with a matrix for weights and a vector for biases. 
Extra Fields: weights, a matrix of values, randomly initialized. Biases, a vector of biases, randomly initialized.
Extra Methods: A constructor that takes the size of the layer and seed for initialization. Getters for weights and biases (returned by reference).



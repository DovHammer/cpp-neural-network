# Phy 277 Project01. Neural Network.

## Goal
The goal of this project is to implement an Xor gate using a nueral network. 


## Neural Network Design
The network is made up of a sequence of layers that take in input data, map it through the network, which is a composition of functions, and outputs a prediction.
An error function is used to measure how far the predicted data strays from some known data. 
The weights and biases (parameters of each layer) are adjusted proportional to the gradient they affect the error function.
The gradient is calculated through backpropogation, which uses the chain rule on each layer to calculate its individual share. 

## Class Designs

### Vector
The class is constructed by inputting a desired dimension for your vector (has a defualt constructor as well).
It stores the elements in a standard vector.
Methods: .size() outputs the size of the vector. One can input or access specific indices. MakeVector takes a std::vector and turn it into a Vector. Used in Neural Network Class.
Operations:
InnerProduct, VectorAddition, VectorSubtraction, preform the dot product, addition, subtraction, respectivly, on two vectors of the same dimension.  VectorTimesScalar preforms scalar multiplication
Tests: Tested for size, initialization and access, and mathematical accuracy of the operations. 

### Matrix
The class is constructed by inputting two desired dimensions for you matrix (has a defualt constructor as well).
It stores the elements in a 1D vector.
Methods: .Rows() outputs the number of rows in the matrix. .Cols() outputs the number of columns. One can input or access specific indices.
Operations:
MatrixTimesVector: Takes in a matrix and vector as arguments and outputs their product as an object of class Vector.
TransposeTimesVector: Takes in a matrix and vector as arguments and outputs the product of the matrix transpose and vector as an object of class Vector.
Tests: Tested for proper dimensions, initialization and access, and mathematical accuracy of operations.

### Layer
Base class for other layer classes. Has a default constructor and virtual destructor.
Stores the input response, output response, layer gradient, and downstream gradient as Vector classes.
Methods: PropagateForward takes an input vector and returns the layers output response. PropagateBackward takes a downstream gradient and learning rate and returns the gradient for the upstream layer.
Tests: Tested for decleration.
### ReLU
A derived class of Layer. Acts as a (leaky) ReLU
The class is constructed by default as a standard ReLU or explicitly with a desired slope.
Methods: Func applies the function. Deriv calculates the derivative. Overrides propogatebackward and propogateforward. Uses the chain rule.
Tests: Tested for proper size and output of the gradient and ouput vectors. 
### Sigmoid 
A derived class of Layer.A logistic exponential.
The class is constructed by default. 
Methods: Func applies the logisitic exponential function. Deriv applies the derivative of the sigmoid. Uses the chain rule.
Tests: Tested for proper size and output of the function and gradient output vectors.
### Linear Layer
A derived class from layer. Fully connected layer with a matrix for weights and a vector for biases. 
Extra Fields: weights, a matrix of values, randomly initialized. Biases, a vector of biases, randomly initialized.
Extra Methods: A constructor that takes the size of the layer and seed for initialization. Getters for weights and biases (returned by reference).
Tests: Tested for proper weight,bias,vector dimensions and initialization.
### Loss Function
A base class for the different supported loss functions. Prevides a way of measuring the error of the output of a Neural Network.
Methods: Two virtual methods. 1) Evaluate, which evaluates the loss (scalar value). 2) Gradient, which calculates the gradient of the loss function, outputtes as a vector.
Tests: Tested Evaluate and Gradient methods.
### Least Squares
A sub class of Loss Function which can be called to implement the least squares loss function. Outputs the sum of the squares of distances between the truth and prediction (as vectors). Explicitly, sum[(R_i_true - R_i_pred)^2]
The gradient is a vector with ith entry -2[R_i_true-R_i_pred)].
Tests: Tested Evaluate and Gradient methods.
### Binary Cross Entropy
A subclass of Loss Function, which can be called to implement the Binary Cross Entropy loss function.
Outputs the following sum: -1/Nsum[R_i_true*lnR_i_pred + (1-R_i_true)ln(1-R_i_pred)].
The gradient is, sum[-(R_i_true - R_i_pred)/(R_i_pred(1-R_i_pred))]
Tests: Tested Evaluate and Gradient methods. 
### Neural Network
Class for declaring a neural network. Uses default construction. 
The network requires a loss function and layers. We use pointers for proper access. 
Methods: SetLoss which allows the user to set a loss function. The loss will be a pointer to an object derived from LossFunction. AddLayer, which adds a layer to the netwok, a pointer to an object derived from Layer.
Predict, which maps an input vector to an output vector using the defined network. Propagate backward, which takes the gradient of the loss and backpropogates. 
Train, which uses downhill gradient decent to update the network paremeters and minimize the loss. 
Get layer, a method which return a layer. Used for testing.
Tests: tested by training a simple neural network on randomly generated dataset with known weights. 
### MainXor
The final network which simulates the Xor gate. Uses Binary Cross Entropy loss function, ReLU for middle layers, and sigmoid for final layer (to force between 0 and 1).
The training data was created explicitly. Network is declared and training is completed. Results in an accurate prediction (two a couple of decimal points).

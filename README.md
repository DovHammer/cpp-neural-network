# Neural Network

## Goal
The goal of this project is to implement an XOR gate using a neural network.

## Neural Network Design
The network is made up of a sequence of layers that take in input data, map it through the network, which is a composition of functions, and output a prediction.

An error function is used to measure how far the predicted data strays from some known data.

The weights and biases (parameters of each layer) are adjusted proportionally to the gradient of the error function.

The gradient is calculated through backpropagation, which uses the chain rule on each layer to calculate its individual share.

## Class Designs

### Vector
The class is constructed by inputting a desired dimension for your vector (has a default constructor as well). It stores the elements in a standard vector.

Methods: .size() outputs the size of the vector. One can input or access specific indices. MakeVector takes a std::vector and turns it into a Vector. Used in the Neural Network class.

Operations: InnerProduct, VectorAddition, and VectorSubtraction perform the dot product, addition, and subtraction, respectively, on two vectors of the same dimension. VectorTimesScalar performs scalar multiplication.

Tests: Tested for size, initialization and access, and mathematical accuracy of the operations.

### Matrix
The class is constructed by inputting two desired dimensions for your matrix (has a default constructor as well). It stores the elements in a 1D vector.

Methods: .Rows() outputs the number of rows in the matrix. .Cols() outputs the number of columns. One can input or access specific indices.

Operations:
MatrixTimesVector: Takes in a matrix and vector as arguments and outputs their product as an object of class Vector.
TransposeTimesVector: Takes in a matrix and vector as arguments and outputs the product of the matrix transpose and vector as an object of class Vector.

Tests: Tested for proper dimensions, initialization and access, and mathematical accuracy of operations.

### Layer
Base class for other layer classes. Has a default constructor and virtual destructor. Stores the input response, output response, layer gradient, and downstream gradient as Vector objects.

Methods: PropagateForward takes an input vector and returns the layer's output response. PropagateBackward takes a downstream gradient and learning rate and returns the gradient for the upstream layer.

Tests: Tested for declaration.

### ReLU
A derived class of Layer. Acts as a (leaky) ReLU.

The class is constructed by default as a standard ReLU or explicitly with a desired slope.

Methods: Func applies the function. Deriv calculates the derivative. Overrides PropagateBackward and PropagateForward. Uses the chain rule.

Tests: Tested for proper size and output of the gradient and output vectors.

### Sigmoid
A derived class of Layer. A logistic exponential.

The class is constructed by default.

Methods: Func applies the logistic exponential function. Deriv applies the derivative of the sigmoid. Uses the chain rule.

Tests: Tested for proper size and output of the function and gradient output vectors.

### Softmax
The class is constructed by default. Has methods for applying a Softmax function and calculating the derivative. 

### Linear Layer
A derived class from Layer. Fully connected layer with a matrix for weights and a vector for biases.

Extra Fields: weights, a matrix of values, randomly initialized. Biases, a vector of biases, randomly initialized.

Extra Methods: A constructor that takes the size of the layer and seed for initialization. Getters for weights and biases (returned by reference).

Tests: Tested for proper weight, bias, and vector dimensions and initialization.

### Loss Function
A base class for the different supported loss functions. Provides a way of measuring the error of the output of a Neural Network.

Methods: Two virtual methods. 1) Evaluate, which evaluates the loss (scalar value). 2) Gradient, which calculates the gradient of the loss function, outputted as a vector.

Tests: Tested Evaluate and Gradient methods.

### Least Squares
A subclass of Loss Function which can be called to implement the least squares loss function. Outputs the sum of the squares of distances between the truth and prediction (as vectors). Explicitly, sum[(R_i_true - R_i_pred)^2].

The gradient is a vector with ith entry -2(R_i_true - R_i_pred).

Tests: Tested Evaluate and Gradient methods.

### Binary Cross Entropy
A subclass of Loss Function, which can be called to implement the Binary Cross Entropy loss function.

Outputs the following sum: -1/N * sum[R_i_true * ln(R_i_pred) + (1 - R_i_true) * ln(1 - R_i_pred)].

The gradient is sum[-(R_i_true - R_i_pred) / (R_i_pred * (1 - R_i_pred))].

Tests: Tested Evaluate and Gradient methods.

### Neural Network
Class for declaring a neural network. Uses default construction. The network requires a loss function and layers. We use pointers for proper access.

Methods: SetLoss, which allows the user to set a loss function. The loss will be a pointer to an object derived from LossFunction. AddLayer, which adds a layer to the network, a pointer to an object derived from Layer.

Predict, which maps an input vector to an output vector using the defined network. PropagateBackward, which takes the gradient of the loss and backpropagates.

Train, which uses downhill gradient descent to update the network parameters and minimize the loss.

GetLayer, a method which returns a layer. Used for testing.

Tests: Tested by training a simple neural network on a randomly generated dataset with known weights.

### MainXor
A network which simulates the XOR gate. Uses Binary Cross Entropy loss function, ReLU for middle layers, and Sigmoid for final layer (to force outputs between 0 and 1).

The training data was created explicitly. Network is declared and training is completed. Results in an accurate prediction (to a couple of decimal points).

### Main
The final network which classifies digits using the MNIST dataset. Uses Softmax and Categorical Cross Entropy. 
The training data was uploaded. The model trained for 10 epochs, reaching 97.34% after 5 epochs. 

## Build and Run
```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
ctest --test-dir build --output-on-failure
```
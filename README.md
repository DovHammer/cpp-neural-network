#Phy 277 Project01. Neural Network.

##Goal
The goal of this project is to implement an Xor gate using a nueral network. 


##Neural Network Design





##Class Designs

###Vector
The class is constructed by inputting a desired dimension for your vector (has a defualt constructor as well).
It stores the elements in a standard vector.
Methods: .size() outputs the size of the vector. One can input or access specific indices.
Operations:
InnerProduct, VectorAddition, VectorSubtraction, preform the dot product, addition, subtraction, respectivly, on two vectors of the same dimension.  VectorTimesScalar preforms scalar multiplication
Tests: Tested for size, initialization and access, and mathematical accuracy of the operations. 

###Matrix
The class by inputting two desired dimensions for you matrix (has a defualt constructor as well).
It stores the elements in a 1D vector.
Methods: .Rows() outputs the number of rows in the matrix. .Cols() outputs the number of columns. One can input or access specific indices.
Operations:
MatrixTimesVector: Takes in a matrix and vector as arguments and outputs their product as an object of class Vector.
TransposeTimesVector: Takes in a matrix and vector as arguments and outputs the product of the matrix transpose and vector as an object of class Vector.
Tests: Tested for proper dimensions, initialization and access, and mathematical accuracy of operations.

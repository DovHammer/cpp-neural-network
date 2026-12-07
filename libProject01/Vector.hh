#pragma once
#include <vector>
#include <cmath>
#include <stdexcept>
// A vector class which stores input data as a vector<double>. Has default constructor and explcit constructor which allows for dimension. Methods that return size and ith entry

class Vector{

	private: 
		std::vector<double> data; // stores the data
	public:
		//allow for default construction as well
		Vector() = default; 
		virtual ~Vector() = default;
		
		//constructor that takes a dim. Use explicit to stop c++ from trying to convert int to a vector.
		explicit Vector(int dim){
			data.resize(dim);
		}

		//Methods
		int size() { return data.size();} //return the size of the vector
		double& operator() (int i) {
			return data[i]; 
		}// returns the ith entry


};


//Vector Operation Decleration

double InnerProduct(Vector& a, Vector& b);
Vector VectorAddition(Vector& a, Vector& b);
Vector VectorSubtraction(Vector& a, Vector& b);
Vector VectorTimesScalar(Vector& a, double b);

//For NN class
Vector MakeVector(const std::vector<double>& a);

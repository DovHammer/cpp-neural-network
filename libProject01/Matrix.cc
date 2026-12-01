#include <iostream>
#include <stdexcept>
#include "Matrix.hh"
#include "Vector.hh"
//Matrix Operations


Vector MatrixTimesVector(Matrix& a, Vector& b){
	
	//Check for correct dimensions (columns equal size)
	if (a.Cols() != b.size()) { throw std::invalid_argument("Matrix columns must match Vector size.");}

	Vector v(a.Rows());
	for (int r = 0; r< a.Rows(); ++r){
		v(r) = 0.0;
		//dot product the rth column with the vector b and input it as the rth element of v 
		for (int c = 0; c<a.Cols(); ++c){
			v(r) = v(r) + a(r,c)*b(c);
		}	
	}
	return v;
}

Vector TransposeTimesVector(Matrix& a, Vector& b){

	//Check for correct dimensions (rows equal size)
	if (a.Rows() != b.size()) { throw std::invalid_argument("Matrix rows must match Vector size. ");}
	
	Vector v(a.Cols());
	for (int c = 0; c<a.Cols(); ++c){
		v(c) = 0.0;
		//dot product the cth column with the vector b and input it as the cth element of v
		for (int r = 0; r<a.Rows(); ++r){
			v(c) = v(c) + a(r,c)*b(r);
		}
	}
	return v;
}




#include "Matrix.hh"
#include<iostream>
int main(void){
	//Declaration Check
	Matrix mat(4,5);
	
	//Method Check 
	int rows = mat.Rows();
	int cols = mat.Cols();
	if ( std::abs(rows - 4) > 1e-6 or std::abs(cols-5) > 1e-6) return 1;
	 
	mat(2,4) = 3.6;
	if ( std::abs(mat(2,4) - 3.6) > 1e-6) return 1;
	
	//Operations Checks
	Matrix m(2,2); Vector v(2);
	m(0,0) = 1.0; m(0,1) = 2.0; m(1,0) = 3.0; m(1,1) = 4.0;
	v(0) = 5.0; v(1) = 6.0;
	
	//Matrix times vector check
	Vector r = MatrixTimesVector(m,v);
	if ( r.size() != 2) return 1;
	if ( std::abs(r(0) - 17.0) > 1e-6 or std::abs(r(1) - 39.0) >1e-6) return 1;

	//Transpose time vector check 
	Vector t = TransposeTimesVector(m,v);
	if ( std::abs(t(0) -23.0 ) >1e-6 or std::abs(t(1) - 34.0) > 1e-6 ) return 1;

	return 0;
}

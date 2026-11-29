#include "Vector.hh"

//tests the vector.hh

int main(){
	// Decleration test
	Vector v(10);
	if (v.size()!=10) return 1;

	// Assign value and call value test
	v(0) = 1.0;
	if (std::abs(1.0-v(0))>1e-6) return 1;

	// Operations Tests
	Vector a(2); Vector b(2); Vector trueVector(2); double s = 3.0;
	a(0) = 1.0; a(1) = 2.0; b(0) = 3.0; b(1) = 4.0;

	//Dot product test
	double dot = InnerProduct(a,b);
	double trueDot = a(0)*b(0) + a(1)*b(1);
	if( std::abs(dot - trueDot) > 1e-6) return 1;
	 
	//Vector Addition Test
	Vector sum = VectorAddition(a,b);
	trueVector(0) = a(0) + b(0); trueVector(1) = a(1) + b(1);
	if ( std::abs(sum(0) - trueVector(0)) > 1e-6 or std::abs(sum(1) - trueVector(1)) >1e-6) return 1;

	//Vector Subtraction Test
	Vector dif = VectorSubtraction(a,b); trueVector(0) = a(0) - b(0); trueVector(1) = a(1) - b(1); 
	if ( std::abs(dif(0) - trueVector(0)) > 1e-6 or std::abs(dif(1) - trueVector(1)) >1e-6) return 1;

	//S-Mul test
	Vector sMul = VectorTimesScalar(a, s); trueVector(0) = s*a(0); trueVector(1) = s*a(1);
	if ( std::abs(sMul(0) - trueVector(0)) > 1e-6 or std::abs(sum(1) - trueVector(1)) >1e-6) return 1;

	return 0;
}

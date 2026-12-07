#include "Vector.hh"


double InnerProduct(Vector& a, Vector& b){

	//error check to make sure the dimensions are the same
	if( std::abs( a.size()-b.size()) > 1e-6) { throw std::invalid_argument("Vector sizes must match");}
	
	//dot product formula (component wise product and some)
	double sum = 0.0;
	for (int i = 0; i<a.size(); ++i){
		sum = sum + a(i) * b(i);
	}
	return sum;
}

Vector VectorAddition(Vector& a, Vector& b){

	//error check (same as above)
	if( std::abs( a.size() - b.size()) > 1e-6) { throw std::invalid_argument("Vector sizes must match");}

	//component wise sum
	Vector out(a.size());
	for (int i = 0; i< a.size(); ++i){
		out(i) = a(i) + b(i);
	}
	return out;
}

Vector VectorSubtraction(Vector& a, Vector& b){
	//error check
	if(std::abs(a.size() - b.size()) >1e-6) {throw std::invalid_argument("Vector sizes must match");}

	Vector out(a.size());
	for(int i = 0; i<a.size(); ++i){
		out(i) = a(i)-b(i);
	}
	return out;
}

Vector VectorTimesScalar(Vector& a, double b){
	
	Vector out(a.size());
	for(int i = 0; i<a.size(); ++i){
		out(i) = a(i) * b;
	}
	return out;

}

Vector MakeVector(const std::vector<double>& a){
    Vector r(a.size());
    // makes a Vector out of a std::vector. For NN class.
    for (int i = 0; i < a.size(); ++i){
        r(i) = a[i];
    }
    return r;
}

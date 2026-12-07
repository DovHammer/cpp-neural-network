#pragma once
#include<iostream>
#include<cmath>
#include<vector>
#include "Vector.hh"


class Matrix{

	private:
		//We will store the 2D matrix as a 1D array (data)
		std::vector<double> data;
		int matrixRows;
		int matrixColumns;

	public:
		//default construction and destruction
		Matrix() = default;
		~Matrix() = default;
		
		//declaration of matrix specifying rows r and columns c
		Matrix(int r, int c){
			this->matrixRows = r;
			this->matrixColumns = c;
			data.resize(r*c); //allocates spaces for r*c elements 
		}
		//Methods
		int Rows(){ return this->matrixRows;}
		int Cols(){ return this->matrixColumns;}
		double& operator() (int r, int c) {return data[r*this->Cols() + c];} //Each row has column elements. Hence, row r col c is stored at r*col_size + c
};



//Operations


Vector MatrixTimesVector(Matrix& a, Vector& b);
Vector TransposeTimesVector(Matrix& a, Vector& b);

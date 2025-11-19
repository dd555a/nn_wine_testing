#include <iostream>
#include <fstream>
#include <vector>
#include <sstream>
#include <time.h>
#include <stdlib.h>
#include <cmath>
#include <bits/stdc++.h>
class Mat{
	public:
		std::vector<std::vector<long double>> m;
		Mat (){};
		Mat operator +  (const Mat&);
		Mat operator -  (const Mat&);
		Mat operator /= (const Mat&);
		Mat operator *= (const Mat&);
		Mat operator *  (const Mat&);
		Mat operator / (const Mat&);
};

// CSV tools
Mat CSVmatrixparse(std::string filename, char delimiter,bool trimline1) {
	std::ifstream ifile;
	ifile.open(filename);
	Mat mat;
	if (ifile.is_open())
	{
		std::string line;
		long double l = 0.0;
		while (getline(ifile, line)){
			if( trimline1 == true){
				trimline1 = false;
				continue;
			}
			std::string k;
			std::vector<long double>row;
			for (int a=0; a < line.length()+1;a++)
			{
				if( line[a] != delimiter && line[a] != '\0')
				{
					k=k+line[a];
				}
				if(line[a] == delimiter){
					l = atof(k.c_str());
					row.push_back(l);
					k="";
				}
				if(line[a] == '\0'){
					l = atof(k.c_str());
					row.push_back(l);
					mat.m.push_back(row);
					k="";
				}
			}
		}
		return mat;
	}
	else{
		std::cout << "Error: File could not be opened" << std::endl;
		return mat;
	}
}
void CSVmatrixwrite(Mat mat, std::string filename,std::string header){
	std::ofstream offile(filename);
	std::string str;
	if(header != "-"){
		str = header + '\n';
	}
	for (int k = 0; k < mat.m.size();k++){
		for(int b =0; b<mat.m[k].size();b++){
		std::ostringstream strs;
		strs << mat.m[k][b];
		if(b != mat.m[k].size()-1){
			str =str + strs.str()+',';
		}
		else{
			str =str + strs.str();
		}
		//std::cout << str << std::endl;
		}
		str =str+'\n';
	}
	offile << str;
	offile.close();
}

//Vector tools
std::vector<long double> vectorlinear(std::vector<long double> vec1,char operate,std::vector<long double> vec2){
	if(vec1.size() != vec2.size()){
		std::cout << "Error: Matrix dimensions don't match" << std::endl;
	}
	std::vector<long double> vec3;
	for(int a = 0; a < vec1.size(); a++){
		switch(operate){
			case '+':
			vec3.push_back(vec1[a]+vec2[a]);
				break;
			case '-':
			vec3.push_back(vec1[a]-vec2[a]);
				break;
			case '*':
			vec3.push_back(vec1[a]*vec2[a]);
				break;
			case '/':
			vec3.push_back(vec1[a]/vec2[a]);
				break;
		}
	}
	return vec3;
}
long double vectordot(std::vector<long double> vec1,std::vector<long double> vec2){
	if(vec1.size() != vec2.size()){
		std::cout << "Error: Vector dimensions don't match" << std::endl;
	}
	long double l=0.0;
	for(int a = 0; a < vec1.size(); a++){
		l = l + vec1[a]*vec2[a];
	}
	return l;
}
std::vector<long double> matgetcol(Mat m, int col){
	std::vector<long double> vec;
	for(int a=0; a< m.m.size();a++){
		vec.push_back(m.m[a][col]);
	}
	return vec;
}
void dispvec(std::vector<long double>vec){
	std::cout<< '\n' <<std::endl;
	for(int a=0;a<vec.size();a++){
		std::cout << vec[a] << std::endl;
	}
}
void dispvecI(std::vector<int>vec){
	std::cout<< '\n' <<std::endl;
	for(int a=0;a<vec.size();a++){
		std::cout << vec[a] << std::endl;
	}
}
std::vector<int> genrandomVecInt(int l){
	std::vector <int>vec;
	for(int a = 0; a < l; a++){
		int k = rand() % 3;
		vec.push_back(k);
	}
	return vec;
}
std::vector<long double> genrandomVec(int l){
	std::vector <long double>vec;
	for(int a = 0; a < l; a++){
		int k=(rand()%200)-100;
		long double h = 0.01*k;
		vec.push_back(h);
	}
	return vec;
}
long double findmaxminVec(std::vector<long double>input, bool operate){
		long double give = 0.0;
		long double l1 = 0.0;
		for(int j = 0; j < input.size() ; j++){
			if(j ==0){
			give = input[j];
			}
			if(j >= 1){
				l1 = input[j];
				if(operate == true && give < l1){
					give = l1;
				}
				if(operate == false && give > l1){
					give = l1;
				}
			}
		}
		return give;
}	
long double sumvec(std::vector<long double>V){
	long double sum=0.0;
	for(int a=0;a<V.size();a++){
		sum=sum+V[a];
	}
	return sum;
}
long double sumvecABS(std::vector<long double>V){
	long double sum=0.0;
	for(int a=0;a<V.size();a++){
		sum=sum+abs(V[a]);
	}
	return sum;
}
std::vector<long double> vecScal(std::vector<long double>V,long double S){
	std::vector <long double>Vec;
	for(int a=0;a<V.size();a++){
		Vec.push_back(V[a]*S);
	}
	return Vec;
}
std::vector<long double> vecPow2(std::vector<long double>V){
	std::vector <long double>Vec;
	for(int a=0;a<V.size();a++){
		Vec.push_back(V[a]*V[a]);
	}
	return Vec;
}


//Temp tools
std::vector<long double> CSVvectorparse(std::string filename){
	std::ifstream ifile;
	ifile.open(filename);
	std::vector<long double> vec;
	if (ifile.is_open())
	{
		std::string line;
		long double l = 0.0;
		while (getline(ifile, line)){
			l = atof(line.c_str());
			vec.push_back(l);
		}
		return vec;
	}
	else{
		std::cout << "Error: File could not be opened" << std::endl;
		return vec;
	}
}
std::vector<int> CSVvectorintparse(std::string filename){
	std::ifstream ifile;
	ifile.open(filename);
	std::vector<int> vec;
	if (ifile.is_open())
	{
		std::string line;
		while (getline(ifile, line)){
			int l = atof(line.c_str());
			vec.push_back(l);
		}
		return vec;
	}
	else{
		std::cout << "Error: File could not be opened" << std::endl;
		return vec;
	}
}
void CSVvectorwrite(std::vector<long double>vec, std::string filename){
	std::ofstream offile(filename);
	std::string Vec;
	for (int k = 0; k < vec.size();k++){
		std::ostringstream strs;
		strs << vec[k];
		std::string line = strs.str();
		Vec =Vec + line+'\n';
	}
	offile << Vec;
	offile.close();
}
void CSVvectorwriteInt(std::vector<int>vec, std::string filename)
{
	std::ofstream offile(filename);
	std::string Vec;
	for (int k = 0; k < vec.size();k++){
		std::ostringstream strs;
		strs << vec[k];
		std::string line = strs.str();
		Vec =Vec + line+'\n';
	}
	offile << Vec;
	offile.close();
}



// Matrix arithmetic
Mat matrixlinear(Mat mat1,char operate,Mat mat2){
	Mat mat3;
	for(int a = 0; a < mat1.m.size(); a++){
		switch(operate){
			case '+':
			mat3.m.push_back(vectorlinear(mat1.m[a],'+',mat2.m[a]));
				break;
			case '-':
			mat3.m.push_back(vectorlinear(mat1.m[a],'-',mat2.m[a]));
				break;
			case '*':
			mat3.m.push_back(vectorlinear(mat1.m[a],'*',mat2.m[a]));
				break;
			case '/':
			mat3.m.push_back(vectorlinear(mat1.m[a],'/',mat2.m[a]));
				break;
		}
	}
	return mat3;
}
Mat matrixmultiply(Mat mat1,Mat mat2){
	if( mat1.m[0].size() != mat2.m.size()){
		std::cout << "Error: Mat dimensions incompatible" << std::endl;
	}
	Mat mat3;
	for(int k =0; k < mat1.m.size();k++){
		std::vector<long double> row;
		for(int a = 0; a < mat2.m[0].size();a++){
			long double element = 0.0;
			for(int c = 0; c < mat1.m[0].size();c++){
				element =element+ mat1.m[k][c]*mat2.m[c][a];
			}
			row.push_back(element);
		}
		mat3.m.push_back(row);
	}
	return mat3;
}
Mat matrixtranspose(Mat mat){
	Mat tmat;
	for(int col = 0; col < mat.m.size();col++){
		std::vector<long double> row;
		for(int k = 0; k < mat.m.size(); k++){
			row.push_back(mat.m[k][col]);
		}
		tmat.m.push_back(row);
	}
	return tmat;
}
Mat matrixinverse(Mat mat){
	if ( mat.m.size() != mat.m[0].size()){
		std::cout << "Error: Not square matrix" << std::endl; 
	}
	Mat imat = mat;
	Mat omat = mat;
	int n = mat.m.size();
	//make an identiy matrix
	for(int i = 0; i < n;i++){
		for(int j = 0; j < n;j++){
			if( i == j){ 
			imat.m[i][j]=1;
			}
			else{
			imat.m[i][j]=0;
			}
		}
	}
	//top reduction
	//Collumn naviagtion
	for(int u = 0; u < (n-1); u++){
		mat = omat;
		//Navigation within collumn
		for(int a = u+1; a < n; a++){
			//Row operation matrix in [j][i]
			for (int k = 0; k < n;k++){
			imat.m[a][k]=imat.m[a][k]-imat.m[u][k]*(mat.m[a][u]/mat.m[u][u]);
			omat.m[a][k]=omat.m[a][k]-omat.m[u][k]*(mat.m[a][u]/mat.m[u][u]);
			}
		}
	}
	//divide by diagonal
	mat = omat;
	for(int u = 0; u < n; u++){
		for(int a = 0; a < n; a++){
			imat.m[u][a]=imat.m[u][a]/mat.m[u][u];
			omat.m[u][a]=omat.m[u][a]/mat.m[u][u];
		}
	}
//bottom reduction
	for(int u = n-1; u > 0; u--){
		mat = omat;
		for(int a = u-1; a >= 0; a--){
			for (int k = 0; k < n;k++){
			imat.m[a][k]=imat.m[a][k]-imat.m[u][k]*mat.m[a][u];
			omat.m[a][k]=omat.m[a][k]-omat.m[u][k]*mat.m[a][u];
			}
		}
	}
	return imat;
	/*
	*/
}
Mat matrixMultiplyScalar(Mat mat, long double s){
	for(int a =0; a<mat.m.size();a++){
		for(int b =0; b<mat.m[0].size();b++){
			mat.m[a][b]=s*mat.m[a][b];
		}
	}
	return mat;
}
Mat repriMat(Mat mat1){
	Mat mat2=mat1;
	for(int a =0; a < mat1.m.size();a++){
		for(int b = 0; b < mat1.m[0].size();b++){
			mat2.m[a][b]=1/mat1.m[a][b];
		}
	}
	return mat2;
}

// Mat tools (indexing starts at 0)
Mat TsubMat(Mat mat,int row, int col){
	//return a sub matrix from top corner
	if(mat.m.size()<row or mat.m[0].size()<col){
		std::cout << "Error:Out of bounds"<<std::endl;
	}
	Mat smat;
	for(int a=0; a <row; a++){
		std::vector<long double>srow;
		for(int b=0; b<col;b++){
			srow.push_back(mat.m[a][b]);
		}
		smat.m.push_back(srow);
	}
	return smat;
}	
Mat BsubMat(Mat mat,int row, int col){
	//return a sub matrix from bottom corner
	if(mat.m.size()<row or mat.m[0].size()<col){
		std::cout << "Error:Out of bounds"<<std::endl;
	}
	Mat smat;
	for(int a=row; a <mat.m.size(); a++){
		std::vector<long double>srow;
		for(int b=col; b<mat.m[0].size();b++){
			srow.push_back(mat.m[a][b]);
		}
		smat.m.push_back(srow);
	}
	return smat;
}	
Mat genrandomMat(int j, int i){
	Mat mat;
	for(int a=0; a < i; a++){
		mat.m.push_back(genrandomVec(j));
	}
	return mat;
}	
long double findMaxMin(Mat mat,bool operate){
	long double find;
	long double diff;
	long double give;
	for(int a =0; a<mat.m.size();a++){
		find=findmaxminVec(mat.m[a],operate);
		if(a==0){
			diff=find;
		}
		if(operate == true){
			if(find > diff){
				diff = find;
				give = find;
			}	
		}
		if(operate == false){
			if(find < diff){
				diff = find;
				give = find;
			}	
		}

	}
	return give;
}
long double findnearest(Mat mat, long double find){
	long double diff1;
	long double diff2;
	long double give;
	for(int a =0; a<mat.m.size();a++){
		for(int b =0; b<mat.m[0].size();b++){
			diff1=mat.m[a][b]-find;
			if(a==0 && b==0){
				diff2=diff1;
			}
			if(abs(diff1) < abs(diff2)){
				diff2=diff1;
				give=mat.m[a][b];
			}
		}
	}
	return give;
	}

//Matrix scaling
Mat scaleMat1_0(Mat mat){
	long double min = findMaxMin(mat,false);
	long double diff = findMaxMin(mat,true)-min;
	for(int a =0; a<mat.m.size();a++){
		for(int b =0; b<mat.m[0].size();b++){
			mat.m[a][b]=(mat.m[a][b]-min)/diff;
		}
	}
	return mat;
}
class MatSC{
	public:
		std::vector<long double> max;
		std::vector<long double> min;
		Mat m;
};
class MatSR{
	public:
		std::vector<long double> max;
		std::vector<long double> min;
		Mat m;
};
MatSC scaleMat1_0byCol(Mat mat){
	MatSC smat;
	for(int b = 0; b < mat.m[0].size();b++){
		std::vector<long double>v = matgetcol(mat,b);
		long double min = findmaxminVec(v,false);
		long double diff = findmaxminVec(v,true)-min;
		smat.min.push_back(min);
		smat.max.push_back(diff);
		for(int a = 0; a < mat.m.size();a++){
			mat.m[a][b]=(mat.m[a][b]-min)/diff;
		}
	}
	smat.m = mat;
	return smat;
}
MatSR scaleMat1_0byRow(Mat mat){
	MatSR smat;
	for(int b = 0; b < mat.m.size();b++){
		std::vector<long double>v = mat.m[b];
		long double min = findmaxminVec(v,false);
		long double diff = findmaxminVec(v,true)-min;
		smat.min.push_back(min);
		smat.max.push_back(diff);
		for(int a = 0; a < mat.m[0].size();a++){
			mat.m[a][b]=(mat.m[a][b]-min)/diff;
		}
	}
	smat.m=mat;
	return smat;
}
Mat unscaleMat1_0byCol(MatSC smat){
	long double min;
	long double diff;
	for(int b = 0; b < smat.m.m[0].size();b++){
		min=smat.min[b];
		diff=smat.min[b];
		for(int a = 0; a < smat.m.m.size();a++){
			smat.m.m[a][b]=smat.m.m[a][b]*diff+min;
		}
	}
	return smat.m;
}
Mat unscaleMat1_0byRow(MatSR smat){
	long double min;
	long double diff;
	for(int b = 0; b < smat.m.m.size();b++){
		min=smat.min[b];
		diff=smat.min[b];
		for(int a = 0; a < smat.m.m[0].size();a++){
			smat.m.m[a][b]=smat.m.m[a][b]*diff+min;
		}
	}
	return smat.m;
}
long double sumMat(Mat mat){
	long double sum = 0.0;
	for(int a =0; a<mat.m.size();a++){
		for(int b =0; b<mat.m[0].size();b++){
			sum=sum+mat.m[a][b];

		}
	}
	return sum;
}
long double sumMatABS(Mat mat){
	long double sum = 0.0;
	for(int a =0; a<mat.m.size();a++){
		for(int b =0; b<mat.m[0].size();b++){
			sum=sum+abs(mat.m[a][b]);

		}
	}
	return sum;
}
long double sumMat2(Mat mat){
	long double sum = 0.0;
	for(int a =0; a<mat.m.size();a++){
		for(int b =0; b<mat.m[0].size();b++){
			sum=sum+mat.m[a][b]*mat.m[a][b];

		}
	}
	return sum;
}

// Overloaded operators
Mat Mat::operator + (const Mat& param){
	Mat mat;
	mat = matrixlinear(*this,'+',param);
	return mat;
}
Mat Mat::operator - (const Mat& param){
	Mat mat;
	mat = matrixlinear(*this,'-',param);
	return mat;
}
Mat Mat::operator /= (const Mat& param){
	Mat mat;
	mat = matrixlinear(*this,'/',param);
	return mat;
}
Mat Mat::operator *= (const Mat& param){
	Mat mat;
	mat = matrixlinear(*this,'*',param);
	return mat;
}
Mat Mat::operator * (const Mat& param){
	Mat mat;
	mat = matrixmultiply(*this,param);
	return mat;
}
Mat Mat::operator / (const Mat& param){
	Mat inverse = matrixinverse(param);
	Mat mat = matrixmultiply(inverse,*this);
	return mat;
}

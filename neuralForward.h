#include "matrix.h"
#include <math.h>
//Forward propagation
//
//
//Classes
//A single neuron layer. The weights are in the W matrix, the B values in the B  vector, types of activation functions are stored in T
class PLayer{
	public:
		PLayer(){};
		Mat W;
		std::vector<long double> B;
		std::vector<int> T;
};
//Store an entire network, a vector of P layers.
class Network{
	public:
		Network(){};
		std::vector<PLayer> LAR;
};

//Forward functions
//Neuron activation funcytion function
long double perF(long double z,int activation){
	long double o = 0.0;
	switch(activation){
		case 0:
		//sigmoid
			o = 1/(1+exp(-z));
			break;
		case 1:
		//tanh
			o = tanh(z);
			break;
		case 2:
		//linear
			o = z;
			break;

		case 3:
		//rehl
			if(z > 0){o = z;}
			else{o = 0;}
			break;
		case 4:
		//strip the 0 layer
			if(z > 0){o = z;}
			else{o = 0;}
			break;
		default:
		std::cout << "Error: unrecognised activation function" << std::endl;
			return 0;
	}
	return o;
}
//Evaluate Z using matrix algebra with an input vector for a single layer
std::vector<long double> evalZ(Mat W,std::vector<long double>B,std::vector<long double>X){
	std::vector<long double>Z;
	for(int a=0;a<W.m.size();a++){
		Z.push_back(vectordot(W.m[a],X)+B[a]);
	}
	return Z;
}
//Evaluate O, input hte Z vector into the activation function  for the layerj
std::vector<long double> evalO(std::vector<long double>Z,std::vector<int>T){
	std::vector<long double>O;
	for(int a=0;a<Z.size();a++){
		O.push_back(perF(Z[a],T[a]));
	}
	return O;
}
//Evaluate the entire network based on inputs
std::vector<long double> evalNet(Network net,std::vector<long double>X){
	std::vector<long double>O;
	std::vector<long double>Z;
	for(int a=0;a<net.LAR.size();a++){
		Z=evalZ(net.LAR[a].W,net.LAR[a].B,X);
		O=evalO(Z,net.LAR[a].T);
		X=O;
	}
	return O;
}
//Initialization functions
//Initialize a network based on Np - number of perceptrons, intt - the type of activation function.
// 0 - sigmoid,
// 1 - tanh,
// 2- linear 
// 3-RehL, and number of inputs Nx. The weights generated are between -1 and 1 randomly.
PLayer initPLayer(int Np,int Nx,int t){
	PLayer PL;
	PL.W=genrandomMat(Nx,Np);
	PL.B=genrandomVec(Np);
	if(t==9){
		PL.T=genrandomVecInt(Np);
		dispvecI(PL.T);
	}
	else{
		for(int a=0;a<Np;a++){
			PL.T.push_back(t);
		}
	}
	return PL;
}
Network initNet(int Nx,std::vector<int>LNp,std::vector<int>LT){
	Network net;
	for(int a=0;a<LNp.size();a++){
		if(a==0){ 
		net.LAR.push_back(initPLayer(LNp[a],Nx,LT[a]));
		}
		else{
		net.LAR.push_back(initPLayer(LNp[a],LNp[a-1],LT[a]));
		}
	}
	return net;
}
//
//Write the weights of the network to a series of files (I use a customized linux, this may not be practical alsewhere)
void writePLayer(std::string filename,PLayer P,int tag){
	std::ostringstream strs;
	strs << tag;
	std::string tagss = strs.str();
	CSVmatrixwrite(P.W,filename+"_"+tagss+"_W","-");
	CSVvectorwrite(P.B,filename+"_"+tagss+"_B");
	CSVvectorwriteInt(P.T,filename+"_"+tagss+"_T");
}
void writeNet(std::string filename,Network net){
	for(int a=0;a<net.LAR.size();a++){
		writePLayer(filename,net.LAR[a],a);
	}
}
//Reading functions
PLayer parsePLayer(std::string filename,int tag){
	PLayer P;
	std::ostringstream strs;
	strs << tag;
	std::string tagss = strs.str();
	P.W=CSVmatrixparse(filename+"_"+tagss+"_W",',',false);
	P.B=CSVvectorparse(filename+"_"+tagss+"_B");
	P.T=CSVvectorintparse(filename+"_"+tagss+"_T");
	return P;
}
Network parseNet(std::string filename,int numberoflayers){
	Network net;
	for(int a=0;a<numberoflayers;a++){
		net.LAR.push_back(parsePLayer(filename,a));
	}
	return net;
}

//Forward functions
int Classify(int min,int max,long double out){
	int C;
	out = (max-min)*out + min;
	if(long double x=remainder(out,1)>0.5){
		C = int(out+1);
	}
	else{
		C = int(out);
	}
	return C;
}
std::vector<int> ClassifyVec(int min,int max,std::vector<long double>in){
	std::vector<int> out;
	for(int a=0;a<in.size();a++){
		in.push_back(Classify(min,max,in[a]));
	}
	return out;
}
//strips the 0es of a positive double range 0-1, taking off the powers
//returns a positive double 
long double stripZero(long double y){
	long double out;
	if(y>0){
	long double Z=log10(y);
	long double b=Z-remainder(Z,1);
	out = y*pow(10,-(b+1));
	}
	else{
	y=-y;
	long double Z=log10(y);
	long double b=Z-remainder(Z,1);
	out = y*pow(10,-(b+1));
	out = -out;
	}
	return out;
}
std::vector<long double> stripZeroVec(std::vector<long double>in){

	std::vector<long double> out;
	for(int a=0;a<in.size();a++){
		out.push_back(stripZero(in[a]));
	}
	return out;
}


//Tools for using evaluation more effectively
//
//Evaluate matrix recursively over imat matrix.
Mat evalRnet(Network net,Mat imat,int modification){
	Mat omat;
	switch(modification){
		case 0:
			for (int k = 0; k<imat.m.size();k++){
				omat.m.push_back(evalNet(net,imat.m[k]));
			}
			break;
		case 1:
			for (int k = 0; k<imat.m.size();k++){
				omat.m.push_back(stripZeroVec(evalNet(net,imat.m[k])));
			}
			break;
		//signal boost and Classify
		default:
			std::cout<< "Error:Unknown modification"<< std::endl;

	};
	return omat;
}


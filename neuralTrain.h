#include "neuralForward.h"
//Training
//Data is scaled to 0-1 range
//Classes - a network to store the derivatives and required variables for back propagation. 
class tPLayer{
	public:
		tPLayer(){};
		Mat dW;
		std::vector<long double> dB;
		std::vector<long double> Z;
		std::vector<long double> X;
		std::vector<int> T;
};
class tNetwork{
	public:
		tNetwork(){};
		std::vector<tPLayer> tLAR;
		std::vector<long double>out;
};
//1st derivatives of activation functions
long double dperF(long double z,int activation){
	long double o = 0.0;
	switch(activation){
		case 0:
		//sigmoid
			o = 1/(1+exp(-z));
			o=o*o*exp(-z);
			break;
		case 1:
		//tanh
			o = 1-tanh(z)*tanh(z);
			break;
		case 2:
		//linear
			o = 1;
			break;

		case 3:
		//rehl
			if(z > 0){o = 1;}
			else{o = 0;}
			break;
		default:
		std::cout << "Error: unrecognised activation function" << std::endl;
			return 0;
	}
	return o;
}
//2nd derivatives of activation functions
long double d2perF(long double z,int activation){
	long double o = 0.0;
	switch(activation){
		case 0:
		//sigmoid
			o = 1/(1+exp(-z));
			o=o*o*exp(-z);
			break;
		case 1:
		//tanh
			o = 1-tanh(z)*tanh(z);
			break;
		case 2:
		//linear
			o = 1;
			break;

		case 3:
		//rehl
			if(z > 0){o = 1;}
			else{o = 0;}
			break;
		default:
		std::cout << "Error: unrecognised activation function" << std::endl;
			return 0;
	}
	return o;
}
//Calculate the back propagation "path" for a layer
std::vector<long double> getP(std::vector<long double>OldP,std::vector<long double>DZ,Mat W){
	std::vector<long double>NewP;
	for(int a=0;a<W.m[0].size();a++){
		NewP.push_back(DZ[a]*vectordot(OldP,matgetcol(W,a)));
		
	}
	return NewP;
}
//Get the derivatives of activation function in numbers
std::vector<long double> diffZ(std::vector<long double>Z,std::vector<int>T){
	std::vector<long double>dZ;
	for(int a=0;a<T.size();a++){
		dZ.push_back(dperF(Z[a],T[a]));
	}
	return dZ;
}
tPLayer difftPLayer(tPLayer T,std::vector<long double>P){
	tPLayer dT;
	dT.dB=P;
	dT.T=T.T;
	dT.dW=T.dW;
	for(int a=0;a<dT.dW.m.size();a++){
		for(int b=0;b<dT.dW.m[0].size();b++){
		dT.dW.m[a][b]=P[a]*T.X[b];
		}
	}
	return dT;
}

//Training function. Takes a neural net, a matrix of inputs, a matrix of outputs(test data), integer for method. 0 is gradient descent, an integer for error function, and a double for training coeficient
Network train(Network net, Mat IN, Mat OUT,int method,int error,long double mass){
	Network onet;
	//rows of Mat IN are inputs, Rows of Mat OUT are outputs;
	//Feed forward and record all necessary values
	for(int b=0;b<IN.m.size();b++){
		std::vector<long double>O;
		std::vector<long double>Z;
		std::vector<long double>X;
		tNetwork tnet;
		X=IN.m[b];
		for(int a=0;a<net.LAR.size();a++){
			tPLayer T;
			T.dW=net.LAR[a].W;
			T.dB=net.LAR[a].B;
			T.T=net.LAR[a].T;
			T.X=X;
			Z=evalZ(net.LAR[a].W,net.LAR[a].B,X);
			T.Z=Z;
			O=evalO(Z,net.LAR[a].T);
			X=O;
			tnet.tLAR.push_back(T);
		}
		//calculate error
		std::vector<long double>err;
		switch(error){
			//basic
			case 0:
				err=vectorlinear(OUT.m[b],'-',O);
				break;
			//signal boosted
			case 1:
				err=vectorlinear(OUT.m[b],'-',stripZeroVec(O));
				break;
			//case 2:
			case 2:
				err=vectorlinear(OUT.m[b],'-',O);
				break;
			//case 2:
			default:
			std::cout << "Error: unknown error calculation method" << std::endl;
		}
		/*
		*/
		std::vector<long double>dZ;
		//find initial path
		std::vector<long double>P=diffZ(tnet.tLAR[tnet.tLAR.size()-1].Z,tnet.tLAR[tnet.tLAR.size()-1].T);
		//Return all derivatives based in the path
		for(int a=tnet.tLAR.size()-1;a>=0;a--){
			tPLayer dT=difftPLayer(tnet.tLAR[a],P);
			if(a !=0){
				dZ=diffZ(tnet.tLAR[a-1].Z,tnet.tLAR[a-1].T);
				P=getP(P,dZ,tnet.tLAR[a].dW);
			}
			tnet.tLAR[a]=dT;
		}
		switch(method){
			//Gradient descent 1st order
			case 0:
				for(int a=0;a<tnet.tLAR.size();a++){
					for(int c=0;c<err.size();c++){
						//Update equation
						long double errr=-mass*err[c];
						Mat merr=matrixMultiplyScalar(tnet.tLAR[a].dW,errr);
						net.LAR[a].W=net.LAR[a].W-merr;
						std::vector<long double>verr=vecScal(tnet.tLAR[a].dB,errr);
						net.LAR[a].B=vectorlinear(net.LAR[a].B,'-',verr);
					}
					
				}
				break;
			case 1:
			//Jacobi 2nd order
				break;
			case 2:
			//Hessian 2nd order n
				break;
			default:
			std::cout << "Error: unknown training method" << std::endl;
		}
	}
	return net;
}

//returns mean error of the network based on the trained output network and the original input data, add standard deviation and 

//Evaluation functions
void errDistribution(Network onet,Mat expected,Mat imat,int errorfunction){
	Mat TraiO=evalRnet(onet,imat,errorfunction);
	Mat diff=expected-TraiO;
	CSVmatrixwrite(TraiO,"TraiO","-");
	CSVmatrixwrite(diff,"diff","-");
	long double meanErr=100*(sumMatABS(diff)/diff.m.size());
	long double sd=100*pow((sumMat2(diff)/(diff.m.size()-1)),0.5);
	std::cout <<"Mean error:"<< meanErr <<"%"<< std::endl;
	std::cout <<"Error standard deviation:"<< sd << "%"<<std::endl;
}

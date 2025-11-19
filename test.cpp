#include "neuralTrain.h"
#include "matrix.h"
int main(){
	Mat wine_red=CSVmatrixparse("./Wine/winequality-red.csv",';',true);
	Mat wine_white=CSVmatrixparse("./Wine/winequality-white.csv",';',true);

	MatSC scaled_wine_red=scaleMat1_0byCol(wine_red);
	MatSC scaled_wine_white=scaleMat1_0byCol(wine_white);

	Mat scaled_wine_red_input=TsubMat(scaled_wine_red,scaled_wine_red.m.size(),11);
	Mat scaled_wine_red_output=BsubMat(scaled_wine_red,0,11);
	Mat scaled_wine_white_input=TsubMat(scaled_wine_white,scaled_wine_white.m.size(),11);
	Mat scaled_wine_white_output=BsubMat(scaled_wine_white,0,11);

	CSVmatrixwrite(scaled_wine_red_input,"./temp_data/scaled_wine_red_input.csv","-");
	CSVmatrixwrite(scaled_wine_red_input,"./temp_data/scaled_wine_red_output.csv","-");
	CSVmatrixwrite(scaled_wine_white_input,"./temp_data/scaled_wine_white_input.csv","-");
	CSVmatrixwrite(scaled_wine_white_input,"./temp_data/scaled_wine_white_output.csv","-");

	//Create architecture of the network based on 2 files:
	//1. LNp - layer number of perceptrons
	std::vector<int>LNp = CSVvectorintparse("./nn_params/red_wine_percp.csv");
	//1. LNT - layer number of types
	std::vector<int>LT = CSVvectorintparse("./nn_params/red_wine_percp_ty.csv");
	int Nx=11; //number of inputs is 11 in this case
	Network net_red_wine=initNet(Nx,LNp,LT);
	//Initiate networks using random weights
	writeNet("./nn/red_wine_untrained",net_red_wine);

	std::vector<int>LNp_white = CSVvectorintparse("./nn_params/white_wine_percp.csv");
	std::vector<int>LT_white = CSVvectorintparse("./nn_params/white_wine_percp_ty.csv");
	Network net_white_wine=initNet(Nx,LNp_white,LT_white);
	writeNet("./nn/white_wine_untrained",net_red_wine);


	Mat imat=CSVmatrixparse("simat",',',true);
	Mat omat=CSVmatrixparse("somat",',',true);
	Network white_wine_trained=train(net_white_wine, scaled_wine_red_input, scaled_wine_red_output,0,0,2.5);
	Network red_wine_trained=train(net_red_wine, scaled_wine_red_input, scaled_wine_red_output,0,0,2.5);

	std::cout <<"White wine nn stats:" << std::endl;
	errDistribution(net_white_wine_trained,scaled_white_wine_input,scaled_white_wine_output,0);
	writeNet("./nn/white_wine",net_white_wine_trained);

	std::cout <<"Red wine nn stats:" << std::endl;
	errDistribution(net_red_wine_trained,scaled_red_wine_input,scaled_red_wine_output,0);
	writeNet("./nn/red_wine",net_red_wine_trained);
	//Compare the valuoes of TraiO and omat to see the if the training is effective

}

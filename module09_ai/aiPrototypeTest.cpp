#include <iostream>
#include "gxAI.h"
using namespace std;

int main(){
	loadDB();
	cout<<cH<<"Loaded cities: "<<cC<<loadedCityCount<<cR<<"\n";
	runRouteAdvisor();
	return 0;
}
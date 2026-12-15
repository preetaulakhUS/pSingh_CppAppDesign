#include <iostream>
#include <chrono>
#include "../module09_ai/gxAI.h"
using namespace std;

//? fast route score
double calculateRouteScore(double distKm,double etaHours,double avgDensity,bool crossesBay){
	if (distKm<=0.0||etaHours<=0.0) return 0.0;
	double score=100.0-distKm*0.65-etaHours*8.0;
	if (avgDensity>3000.0) score-=6.0;
	if (crossesBay) score-=5.0;
	if (score<0.0) score=0.0;
	return score;
}

//? score and time all cities from one origin
void runRouteScorer(){
	cout<<cH<<"=== FAST ROUTE SCORER ==="<<cR<<"\n";
	string originName=getString("Enter origin city: ");
	capitalise(&originName);

	Location origin;
	if (!origin.load(originName)){
		cout<<cA<<"City \""<<originName<<"\" not found.\n"<<cR;
		return;
	}

	City *counties[5]={alamedaCities,contraCostaCities,sanFranciscoCities,sanMateoCities,santaClaraCities};
	int counts[5]={iAL,iCC,iSF,iSM,iSC};

	string bestCity="";
	double bestScore=-1.0, bestDist=0.0;
	int checked=0;

	auto t1=chrono::high_resolution_clock::now();
	for (int c=0;c<5;c++){
		for (int i=0;i<counts[c];i++){
			if (counties[c][i].name==origin.getCity()) continue;
			Vector3D pos=toCartesian(counties[c][i].latitude,counties[c][i].longitude);
			double dist=calculateDistance(origin.getPosition(),pos);
			bool bay=crossesBayWater(origin.getLatitude(),origin.getLongitude(),counties[c][i].latitude,counties[c][i].longitude);
			double s=calculateRouteScore(dist,dist/35.0,(origin.getDensity()+counties[c][i].density)/2.0,bay);
			checked++;
			if (s>bestScore){
				bestScore=s;
				bestCity=counties[c][i].name;
				bestDist=dist;
			}
		}
	}
	auto t2=chrono::high_resolution_clock::now();
	auto us=chrono::duration_cast<chrono::microseconds>(t2-t1).count();

	cout<<"\n"<<cWh<<"Checked    : "<<cC<<checked<<" cities"<<cR<<"\n";
	cout<<cWh<<"Time       : "<<cT<<us<<" microseconds"<<cR<<"\n";
	cout<<cWh<<"Best Route : "<<cC<<origin.getCity()<<" -> "<<bestCity<<cD<<" ("<<bestDist<<" km, score "<<bestScore<<")\n\n"<<cR;
}
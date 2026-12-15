#include <iostream>
#include "../module12_efficiency/gxPerformance.h"
using namespace std;

//? seven step (as in the module 14 code example) dispatch agent loop
int main(){
	loadDB();
	cout<<cH<<"=== DISPATCH AI AGENT ==="<<cR<<"\n";

	while (true){
		string goal=getString("\nEnter dispatch goal: ");
		string c1, c2, mode;
		if (!parseInstruction(goal,c1,c2,mode)){
			cout<<cA<<"Need two valid Bay Area city names.\n"<<cR;
			continue;
		}

		Location loc1, loc2;
		loc1.load(c1); loc2.load(c2);
		double dist=loc1.distanceTo(loc2);
		bool bay=crossesBayWater(loc1.getLatitude(),loc1.getLongitude(),loc2.getLatitude(),loc2.getLongitude());
		double score=calculateRouteScore(dist,dist/40.0,(loc1.getDensity()+loc2.getDensity())/2.0,bay);

		cout<<cWh<<"Plan: "<<c1<<" -> "<<c2<<" ("<<mode<<", "<<dist<<" km, score "<<score<<")\n"<<cR;
		if (bay||score<60.0){
			cout<<cT<<"Human approval required before dispatch.\n"<<cR;
			char ok=getChar("Approve dispatch? (y/n): ","yYnN");
			if (ok=='y'||ok=='Y') cout<<cC<<"Dispatch confirmed.\n"<<cR;
			else cout<<cA<<"Dispatch cancelled.\n"<<cR;
		} else {
			cout<<cC<<"Route within safe limits. Dispatch confirmed automatically.\n"<<cR;
		}

		char again=getChar("Another goal? (y/n): ","yYnN");
		if (again=='n'||again=='N') break;
	}
	return 0;
}
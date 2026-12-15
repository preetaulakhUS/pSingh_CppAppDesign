#include <iostream>
#include "../module08_validation/gxValidation.h"
using namespace std;

//? convert sentence to two city names and travel instruction
bool parseInstruction(string sentence,string &city1,string &city2,string &mode){
	for (int i=0;i<(int)sentence.length();i++) sentence[i]=tolower(sentence[i]);

	mode="balanced";
	if (sentence.find("fast")!=string::npos||sentence.find("quick")!=string::npos||sentence.find("drive")!=string::npos) mode="fast";
	else if (sentence.find("walk")!=string::npos||sentence.find("slow")!=string::npos) mode="walk";
	else if (sentence.find("bike")!=string::npos||sentence.find("bicycle")!=string::npos||sentence.find("cycle")!=string::npos) mode="bike";
	else if (sentence.find("transit")!=string::npos||sentence.find("bart")!=string::npos||sentence.find("bus")!=string::npos) mode="transit";

	City *counties[5]={alamedaCities,contraCostaCities,sanFranciscoCities,sanMateoCities,santaClaraCities};
	int counts[5]={iAL,iCC,iSF,iSM,iSC};
	int pos1=99999, pos2=99999;
	city1=""; city2="";
	string work=sentence;

	for (int targetLen=30;targetLen>=3;targetLen--){
		for (int c=0;c<5;c++){
			for (int i=0;i<counts[c];i++){
				string low=counties[c][i].name;
				if ((int)low.length()!=targetLen) continue;
				for (int k=0;k<(int)low.length();k++) low[k]=tolower(low[k]);
				size_t p=work.find(low);
				if (p!=string::npos){
					bool leftOk=(p==0||!isalpha(work[p-1]));
					bool rightOk=(p+low.length()==work.length()||!isalpha(work[p+low.length()]));
					if (!leftOk||!rightOk) continue;
					for (int k=0;k<(int)low.length();k++) work[p+k]='#';
					int idx=(int)p;
					if (idx<pos1){
						pos2=pos1; city2=city1;
						pos1=idx; city1=counties[c][i].name;
					} else if (idx<pos2&&counties[c][i].name!=city1){
						pos2=idx; city2=counties[c][i].name;
					}
				}
			}
		}
	}
	return (!city1.empty()&&!city2.empty()&&city1!=city2);
}

//? prototype AI
void runRouteAdvisor(){
	cout<<cH<<"=== AI ROUTE ADVISOR ==="<<cR<<"\n";
	cout<<cD<<"Example \"fastest way from Oakland to San Francisco\"\n"<<cR;
	string input=getString("\nEnter request: ");

	string c1, c2, mode;
	if (!parseInstruction(input,c1,c2,mode)){
		cout<<cA<<"Could not find two Bay Area cities in that sentence.\n"<<cR;
		return;
	}

	Location loc1, loc2;
	if (!loc1.load(c1)||!loc2.load(c2)){
		cout<<cA<<"Failed to load city data.\n"<<cR;
		return;
	}

	double dist=loc1.distanceTo(loc2);
	bool bay=crossesBayWater(loc1.getLatitude(),loc1.getLongitude(),loc2.getLatitude(),loc2.getLongitude());
	if (bay){
		Location sj, rich, sf;
		sj.load("San Jose"); rich.load("Richmond"); sf.load("San Francisco");
		double south=loc1.distanceTo(sj)+sj.distanceTo(loc2);
		double north=(loc1.getLongitude()>loc2.getLongitude())?loc1.distanceTo(rich)+rich.distanceTo(sf)+sf.distanceTo(loc2):loc1.distanceTo(sf)+sf.distanceTo(rich)+rich.distanceTo(loc2);
		dist=(north<south)?north:south;
	}

	if (dist<=0.0){
		cout<<cA<<"Invalid route distance.\n"<<cR;
		return;
	}

	string suggest="Transit";
	double speed=32.0;
	if (mode=="walk"){suggest="Walking";speed=walkSpeed;}
	else if (mode=="bike"){suggest="Bicycle";speed=16.0;}
	else if (mode=="transit"){suggest="Transit";speed=32.0;}
	else if (mode=="fast"){suggest="Car";speed=55.0;}
	else if (dist>20.0){suggest="Car";speed=55.0;}
	else if (dist<=8.0){suggest="Bicycle";speed=16.0;}

	double eta=dist/speed;
	int hrs=(int)eta;
	int mins=(int)((eta-hrs)*60);

	cout<<"\n"<<cWh<<"Route     : "<<cC<<c1<<" -> "<<c2<<cR<<"\n";
	cout<<cWh<<"CrossBay  : "<<(bay?cW+"Yes (land bypass)":cC+"No")<<cR<<"\n";
	cout<<cWh<<"Distance  : "<<dist<<" km\n";
	cout<<cWh<<"Suggested : "<<cT<<suggest<<cR<<"\n";
	cout<<cWh<<"ETA       : "<<cC<<hrs<<" h "<<mins<<" min"<<cR<<"\n\n";
}
#include <iostream>
#include "../module12_efficiency/gxPerformance.h"
using namespace std;

//? binary search lookup by county
void searchCityBinary(){
	cout<<cH<<"County (1 Alameda, 2 Contra Costa, 3 SF, 4 San Mateo, 5 Santa Clara)\n"<<cR;
	int c=getInt("==> ",1,5);
	City *arr=alamedaCities; int count=iAL;
	if (c==2){arr=contraCostaCities;count=iCC;}
	else if (c==3){arr=sanFranciscoCities;count=iSF;}
	else if (c==4){arr=sanMateoCities;count=iSM;}
	else if (c==5){arr=santaClaraCities;count=iSC;}

	sortCitiesByName(arr,count);
	string name=getString("City name: ");
	capitalise(&name);
	int idx=binarySearchCity(arr,count,name);
	if (idx==-1) cout<<cA<<"Not found.\n"<<cR;
	else activeUser->viewRecord(arr[idx]);
	system("pause");
}

//? admin data entry
void adminManageRecords(){
	if (!activeUser->canAdd()){cout<<cA<<"Admin only.\n"<<cR;system("pause");return;}
	int act=getInt("1 Add City, 2 Delete City, 0 Back: ",0,2);
	if (act==0) return;
	int c=getInt("County (1 to 5): ",1,5);
	City *arr=alamedaCities; int *cnt=&iAL; int cap=20;
	if (c==2){arr=contraCostaCities;cnt=&iCC;cap=50;}
	else if (c==3){arr=sanFranciscoCities;cnt=&iSF;cap=1;}
	else if (c==4){arr=sanMateoCities;cnt=&iSM;cap=33;}
	else if (c==5){arr=santaClaraCities;cnt=&iSC;cap=23;}

	if (act==1){
		City nc;
		nc.name=getString("City name: ");
		capitalise(&nc.name);
		nc.latitude=getDouble("Latitude: ",36.5,38.5);
		nc.longitude=getDouble("Longitude: ",-123.0,-121.0);
		nc.population=getInt("Population: ",1,2000000);
		nc.density=getDouble("Density: ",1.0,50000.0);
		nc.zips="00000";
		sessionAdmin.addRecord(arr,*cnt,cap,nc);
	} else {
		string del=getString("City to delete: ");
		capitalise(&del);
		sessionAdmin.deleteRecord(arr,*cnt,del);
	}
	loadedCityCount=iAL+iCC+iSF+iSM+iSC;
	system("pause");
}

int main(){
	loadDB();
	system("cls");
	if (!loginPrompt()) return 0;

	int choice=-1;
	while (choice!=0){
		system("cls");
		cout<<cH<<"=== AZIMUTH GX MINI PROJECT ==="<<cR<<"\n";
		activeUser->printProfile();
		cout<<"\n  1) Analyse City\n  2) Compare Cities\n  3) List County\n"
		    <<"  4) Binary Search City\n  5) AI Route Advisor\n  6) Fast Route Scorer\n";
		if (activeUser->getRole()=="Admin")
			cout<<"  7) Regional Summary\n  8) Add or Delete City\n";
		cout<<"  0) Exit\n";

		int maxOpt=(activeUser->getRole()=="Admin")?8:6;
		choice=getInt("\n==> ",0,maxOpt);
		system("cls");

		if (choice==1) analyseCity();
		else if (choice==2) compareCities();
		else if (choice==3) listCounty();
		else if (choice==4) searchCityBinary();
		else if (choice==5){runRouteAdvisor();system("pause");}
		else if (choice==6){runRouteScorer();system("pause");}
		else if (choice==7&&activeUser->getRole()=="Admin") adminRegionalSummary();
		else if (choice==8&&activeUser->getRole()=="Admin") adminManageRecords();
	}
	return 0;
}
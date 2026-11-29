#include "logger.h"
#include <fstream>
bool saveGameStateToFile(const char* filename,int playerFloor, int playerRoom,int energy, int time, int score,const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount,const bool objectives[NUM_OBJECTIVES], int emergencyTripsLeft,const char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],const int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR]) {
    std::ofstream file(filename);
    if (!file) 
    return false;
file<<playerFloor<<" "<<playerRoom<<" " <<energy<< " "<<time<< " "<< score<< " "<<emergencyTripsLeft <<"\n";
file << inventoryCount << "\n";  
for (int i=0;i <inventoryCount;i++)
file<<inventory[i]<< " ";
file << "\n";
for (int i=0;i <NUM_OBJECTIVES;i++)
file<< (objectives[i]? 1 : 0)<< " ";
file<< "\n";
for (int f= 0;f< NUM_FLOORS;f++) {
    for(int r=0;r <ROOMS_PER_FLOOR;r++) {
        file <<entityCounts[f][r] <<" ";
            for(int e =0;e <entityCounts[f][r];e++)
            file<<roomEntities[f][r][e]<< " ";
            file<< "\n";
    }   
    }
    file.close();
    return true;}
bool loadGameStateFromFile(const char* filename,int& playerFloor, int& playerRoom,int& energy, int& time, int& score,char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,bool objectives[NUM_OBJECTIVES], int& emergencyTripsLeft,char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR]) {
    std::ifstream file(filename);
    if(!file) 
    return false;
file>>playerFloor >>playerRoom >>energy>> time>> score>>emergencyTripsLeft;
file >>inventoryCount;
for(int i=0;i <inventoryCount;i++)
    file >>inventory[i];
for(int i =0;i <NUM_OBJECTIVES;i++) {
    int v;file>>v; objectives[i]=(v == 1);
    }
    for(int f=0;f< NUM_FLOORS;f++) {
        for(int r=0;r <ROOMS_PER_FLOOR;r++) {
        file >>entityCounts[f][r];
        for (int e= 0; e < entityCounts[f][r];e++)
        file >> roomEntities[f][r][e];}
    }
    file.close();
    return true;
}
void writeGameSummaryReport(const char* filename,int score, int remainingEnergy, int remainingTime,const bool objectives[NUM_OBJECTIVES], bool victory) {
    std::ofstream file(filename);
    if (!file) return;
    file<<"=== THE LAST TRAIN - SESSION SUMMARY ===\n";
    file<< "Result:" <<(victory ?"VICTORY" :"DEFEAT")<< "\n";
    file << "Final Score: "<< score << "\n";
    file<< "Energy Left: " << remainingEnergy <<"\n";
    file << "Time Left: "<< remainingTime<<"\n";
    file<< "\nObjective Checklist:\n";

    const char* names[NUM_OBJECTIVES] = {"Master Key","Clue 4","Clue 2", "Clue 7", "Cabinet Unlocked", "Train Key", "Fuse Collected","FuseInstalled","Lift Pass","Lift 2 Active","Passenger Rescued","Cat Carrier","Cat Secured","Train Prepared","Mission Won","Mission Failed"};
    for(int i =0;i<NUM_OBJECTIVES;i++)
        file<< "  [" <<(objectives[i]?'X' :' ')<< "] " <<names[i]<< "\n";
    file.close();}
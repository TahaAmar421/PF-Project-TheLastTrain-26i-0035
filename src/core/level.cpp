#include "level.h"
#include "util.h"
#include <fstream>
#include <cstring>

const char* getEntityName(char entitySymbol) {
    switch (entitySymbol) {
        case ENT_MASTER_KEY:        
        return "Master Key";
        case ENT_ENERGY_PACK:       
        return "Energy Pack";
        case ENT_EMERGENCY_TOOLKIT: 
        return "Emergency Toolkit";
        case ENT_CLUE_4:            
        return "Clue Digit 4";
        case ENT_FUSE:              
        return "Fuse";
        case ENT_CAT:               
        return "Cat";
        case ENT_CONTROL_PANEL:     
        return "Control Panel";
        case ENT_LIFT_PASS:         
        return "Lift Pass";
        case ENT_PASSENGER:         
        return "Passenger";
        case ENT_MEDICAL_KIT:       
        return "Medical Kit";
        case ENT_EMERGENCY_CARD:    
        return "Emergency Access Card";
        case ENT_CLUE_2:            
        return "Clue Digit 2";
        case ENT_CLUE_7:            
        return "Clue Digit 7";
        case ENT_CABINET_TRAIN_KEY: 
        return "Cabinet / Train Key";
        case ENT_CAT_CARRIER:       
        return "Cat Carrier";
        case ENT_OBSERVATION_TOKEN: 
        return "Observation Token";
        default:                    
        return "Unknown";}
}

bool validateStartingRoom(int startFloor, int startRoom,const char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1]) {
    (void)horizontalConn;
    if(startFloor< 1||startFloor >NUM_FLOORS)     
    return false;
    if(startRoom < 1|| startRoom  >ROOMS_PER_FLOOR) 
    return false;
    return true;}
bool loadInitialState(const char* filename, int& playerFloor, int& playerRoom,int& energy, int& time, int& score,char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,bool objectives[NUM_OBJECTIVES], int& emergencyTripsLeft) {
    std::ifstream file(filename);
    if (!file) 
    return false;
    file.close();
    playerFloor= 1;
    playerRoom=1;
    energy =INITIAL_ENERGY;
    time = INITIAL_TIME;
    score= INITIAL_SCORE;
    inventoryCount =0;
    emergencyTripsLeft = 0;
    for(int i =0; i< NUM_OBJECTIVES;i++)
    objectives[i] =false;
    (void)inventory;
    return true;
}

bool loadBuildingMap(const char* filename,char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1],char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR]) {
    std::ifstream file(filename);
    if (!file) 
    return false;
    for(int f = 0;f <NUM_FLOORS;f++) {
        for(int r= 0; r <ROOMS_PER_FLOOR-1; r++) 
        horizontalConn[f][r] =CONN_NONE;
        for(int r=0;r < ROOMS_PER_FLOOR;r++)     
        entityCounts[f][r]=0; }
    char line[MAX_LINE_LEN];
    char entityLine[MAX_LINE_LEN];
    int floorsDone = 0;

    while(floorsDone <NUM_FLOORS && file.getline(line, MAX_LINE_LEN)) {
        int len =(int)std::strlen(line);
        int floorNum = -1;
        for (int c =0; c+4 < len; c++) {
            if (line[c]=='F'&& line[c+1]>='1' &&line[c+1]<='5'&&line[c+2]=='-'&& line[c+3]=='R'&&line[c+4]=='1') {
                floorNum =line[c+1] - '0';
                break;}
        }
        if(floorNum == -1) 
        continue;  
    int f =floorNum-1;
    for (int c =0;c +4 <len;c++) {
        if (line[c]=='F'&& (line[c+1]-'0')==floorNum &&line[c+2]=='-' && line[c+3]=='R') {
            int roomNum =line[c+4] -'0';
            if(roomNum>= 2&&roomNum<=ROOMS_PER_FLOOR) {
                int k =c - 1;
                while(k >=0 &&line[k]==' ') k--;
                if (k >= 0) 
                horizontalConn[f][roomNum - 2]= line[k];}
        }
        }
        if (file.getline(entityLine, MAX_LINE_LEN)) {
            int elen=(int)std::strlen(entityLine);
            int startCol[4]={9, 21, 33, 45};
            int endCol[4]={19, 31, 43, 55};
            for(int r =0;r<ROOMS_PER_FLOOR;r++) {
                for (int col=startCol[r]; col<= endCol[r]&&col < elen;col++) {
                char ch=entityLine[col];
                if (!stringEquals(getEntityName(ch),"Unknown")) {
                    int n=entityCounts[f][r];
                        if(n < MAX_ENTITIES_PER_ROOM){
                            roomEntities[f][r][n] = ch;
                            entityCounts[f][r] = n + 1;}
                }
                }
                }
        }
floorsDone++;
    }
file.close();
    return true;}
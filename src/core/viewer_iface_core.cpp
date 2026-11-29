#include "viewer_iface.h"
#include "util.h"
#include "level.h"  
#include <iostream>    

void renderDashboard(int playerFloor,int playerRoom,int energy,int time,int score,const char inventory[MAX_INVENTORY_CAPACITY],int inventoryCount,int emergencyTripsLeft) {
    printHeader("THE LAST TRAIN");
    std::cout<<"Location: F"<<playerFloor <<"-R" <<playerRoom << "\n";
    std::cout<<"Energy: "<<energy<<" / " <<MAX_ENERGY<< "\n";
    std::cout<<"Time: "<<time <<" / " <<MAX_TIME<<"\n";
    std::cout<<"Points: "<<score<<"\n";
    std::cout<<"Emergency trips left : "<<emergencyTripsLeft << "\n";
    std::cout<<"Inventory: ";
    if (inventoryCount == 0) {
        std::cout << "(empty)";
    }else {
        for(int i=0;i< inventoryCount;i++) {
            std::cout<< inventory[i];
            if(i <inventoryCount - 1)
            std::cout << ", ";
        }
    }
    std::cout <<"\n~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n";
}void renderRoomDetails(int floor, int room,const char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],int entityCount) {
    std::cout<<"You are in rom F"<<floor<<"-R"<<room << ".\n";
    if(entityCount== 0){
    std::cout << "This room is empty.\n";
return;
    }
std::cout<<"You see:\n";
for(int i=0;i<entityCount; i++) {
        char symbol =roomEntities[floor - 1][room - 1][i];
        std::cout<< "  " << symbol<< " - " << getEntityName(symbol) << "\n";
    }

}

void renderAsciiBuilding(int playerFloor, int playerRoom) {
    std::cout<< "\n   BUILDING MAP (you = P)\n";
    for (int f=NUM_FLOORS;f >=1;f--) {          // top floor printed first
    std::cout<< "Floor "<< f<<": ";
    for (int r = 1;r<=ROOMS_PER_FLOOR; r++) {
        if (f ==playerFloor && r == playerRoom)
            std::cout<< "[P]";
            else
            std::cout << "[R" << r << "]";
        }
        std::cout <<"\n";
    }
    std::cout<< "\n";
}void renderObjectivesChecklist(const bool objectives[NUM_OBJECTIVES]) {
    std::cout<< "OBJECTIVES:\n";
    std::cout<<"  ["<< (objectives[OBJ_MASTER_KEY]? 'X' : ' ') << "] Master Key\n";
    std::cout<<"  ["<<(objectives[OBJ_CABINET_UNLOCKED]? 'X' : ' ') << "]Cabinet Unlocked\n";
    std::cout<<"  ["<<(objectives[OBJ_TRAIN_KEY]? 'X' : ' ')<< "] Train Key\n";
    std::cout<<"  ["<<(objectives[OBJ_FUSE_INSTALLED]? 'X' : ' ') << "]Fuse Installed\n";
    std::cout<<"  ["<<(objectives[OBJ_LIFT_PASS]? 'X' : ' ')<< "] Lift Pass\n";
    std::cout<<"  ["<< (objectives[OBJ_PASSENGER_RESCUED]? 'X' : ' ')<< "] Passenger Rescued\n";
    std::cout<<"  ["<< (objectives[OBJ_CAT_SECURED]? 'X' : ' ')<< "] Cat Secured\n";
    std::cout<<"  ["<<(objectives[OBJ_TRAIN_PREPARED]? 'X' : ' ')<< "] Train Prepared\n";
}

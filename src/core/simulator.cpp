#include "simulator.h"
#include "physics.h"
#include "switches.h"
#include "logger.h"
#include "viewer_iface.h"
#include "util.h"
#include "level.h"
#include <iostream>
bool handleMoveCommand(int targetFloor, int targetRoom, int& currentFloor, int& currentRoom,int& energy, int& time,const char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1],const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount,int& emergencyTripsLeft, bool lift2Operational) 
{
    char connType;
    if(!isDirectlyConnected(currentFloor ,currentRoom,targetFloor,targetRoom, horizontalConn,connType))
        return false;
    if (!canTraverse(targetFloor, targetRoom,connType, inventory,inventoryCount,emergencyTripsLeft,lift2Operational))
        return false;
    int dE, dT;
    if(connType==CONN_WINDOW) {
        dE=COST_MOVE_WINDOW_ENERGY;
        dT=COST_MOVE_WINDOW_TIME;
    } 
    else if(connType== '1'|| connType =='2') {
        dE=COST_MOVE_LIFT_ENERGY;
        dT=COST_MOVE_LIFT_TIME;
    } 
    else {
        dE=COST_MOVE_ORDINARY_ENERGY;
        dT=COST_MOVE_ORDINARY_TIME;
    }
if(connType=='2'&& !lift2Operational && emergencyTripsLeft > 0)
emergencyTripsLeft--;
energy = clampInt(energy + dE ,0, MAX_ENERGY);
time =clampInt(time +dT, 0, MAX_TIME);
currentFloor=targetFloor;
currentRoom= targetRoom;
return true;
}
bool handleInspectCommand(int currentFloor, int currentRoom, int& energy, int& time,const char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],int entityCount, bool objectives[NUM_OBJECTIVES], int& score) {
    (void)objectives;
    (void)score;
    renderRoomDetails(currentFloor,currentRoom,roomEntities, entityCount);
    energy =clampInt(energy + COST_INSPECT_ENERGY ,0, MAX_ENERGY);
    time= clampInt(time + COST_INSPECT_TIME,0,  MAX_TIME);
    return true;}
bool handleCollectCommand(char itemSymbol, int currentFloor, int currentRoom,int& energy, int& time, int& score,char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],int& entityCount, char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,bool objectives[NUM_OBJECTIVES]) {
    if(itemSymbol==ENT_PASSENGER ||itemSymbol== ENT_CAT ||itemSymbol ==ENT_CABINET_TRAIN_KEY||itemSymbol ==ENT_CONTROL_PANEL)
    return false;
int f =currentFloor-1 ,r  =currentRoom- 1;
int idx = -1;
for(int e=0;e<entityCount;e++)
if(roomEntities[f][r][e]==itemSymbol) {
idx = e;
break;}
if(idx == -1)
return false;
bool consumable =(itemSymbol ==ENT_ENERGY_PACK ||itemSymbol ==ENT_EMERGENCY_TOOLKIT||itemSymbol == ENT_OBSERVATION_TOKEN);
if (!consumable &&inventoryCount>=MAX_INVENTORY_CAPACITY)
return false;
energy =clampInt(energy +COST_ITEM_PICKUP_ENERGY,0, MAX_ENERGY);
time= clampInt(time + COST_ITEM_PICKUP_TIME, 0, MAX_TIME);

if (itemSymbol ==ENT_ENERGY_PACK)
energy =clampInt(energy +BONUS_ENERGY_PACK,0, MAX_ENERGY);
else if(itemSymbol ==ENT_EMERGENCY_TOOLKIT)
energy =clampInt(energy+BONUS_EMERGENCY_TOOLKIT,0,MAX_ENERGY);
else if (itemSymbol==ENT_OBSERVATION_TOKEN)
time=clampInt(time + BONUS_OBSERVATION_TOKEN, 0, MAX_TIME);
else
        addItem(inventory, inventoryCount, itemSymbol);

if(itemSymbol ==ENT_MASTER_KEY) {
objectives[OBJ_MASTER_KEY] =true;
score += SCORE_KEY_COLLECT;
} 
else if(itemSymbol == ENT_CLUE_4) {
objectives[OBJ_CLUE_4]=true;
score += SCORE_CLUE_FOUND;}
else if(itemSymbol== ENT_CLUE_2) {
objectives[OBJ_CLUE_2] = true;
score += SCORE_CLUE_FOUND;
} 
else if(itemSymbol ==ENT_CLUE_7) {
objectives[OBJ_CLUE_7]=true;
score +=SCORE_CLUE_FOUND;
} 
else if(itemSymbol==ENT_LIFT_PASS) {
objectives[OBJ_LIFT_PASS]=true;
score += SCORE_LIFT_PASS;
    } 
else if(itemSymbol == ENT_FUSE) {
objectives[OBJ_FUSE_COLLECTED] = true;
}else if (itemSymbol == ENT_CAT_CARRIER) {
objectives[OBJ_CAT_CARRIER] = true;}
for(int e =idx;e <entityCount-1; e++)
roomEntities[f][r][e]=roomEntities[f][r][e + 1];
entityCount--;
return true;
}
bool handleUseCommand(char itemSymbol, int currentFloor, int currentRoom,int& energy, int& time, int& score,char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount, bool objectives[NUM_OBJECTIVES]) {
    if (!hasItem(inventory, inventoryCount, itemSymbol))
    return false;
bool success = false;
if (itemSymbol== ENT_MEDICAL_KIT && currentFloor  ==4 && currentRoom==1 && !objectives[OBJ_PASSENGER_RESCUED]) {
objectives[OBJ_PASSENGER_RESCUED] =true;
score += SCORE_RESCUE_PASSENGER;
removeItem(inventory, inventoryCount, ENT_MEDICAL_KIT);
success=true;
} 
else if(itemSymbol== ENT_CAT_CARRIER && currentFloor==3 && currentRoom==3 && !objectives[OBJ_CAT_SECURED]) {
objectives[OBJ_CAT_SECURED] = true;
score +=SCORE_SECURE_CAT;
success=true;} 
else if (itemSymbol ==ENT_FUSE && currentFloor ==  3 && currentRoom ==4 && !objectives[OBJ_FUSE_INSTALLED]) {
    if (installFuseControlPanel(inventory, inventoryCount, objectives, score))
    success =true; }
    if (!success)
    return false;
energy =clampInt(energy+COST_ITEM_USE_ENERGY,  0, MAX_ENERGY);
    time= clampInt(time+COST_ITEM_USE_TIME ,0, MAX_TIME);
return true;
}
bool handleUnlockCabinetCommand(const char* code, int currentFloor, int currentRoom,bool objectives[NUM_OBJECTIVES], int& score,char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],int& entityCount) {
if(currentFloor !=5 ||currentRoom !=1)
return false;
if(objectives[OBJ_CABINET_UNLOCKED])
return false;
if(!verifyCabinetCode(code, objectives))
return false;
objectives[OBJ_CABINET_UNLOCKED] =true;
score+=SCORE_CABINET_UNLOCK;
objectives[OBJ_TRAIN_KEY] =true;
score +=SCORE_TRAIN_KEY;

int f =currentFloor - 1 ,r =currentRoom-1;
for(int e =0;e <entityCount;e++)
if(roomEntities[f][r][e] ==ENT_CABINET_TRAIN_KEY) {
for (int k=e;k< entityCount -1; k++)
roomEntities[f][r][k] =roomEntities[f][r][k+1];
entityCount--;
break;}
return true;
}
bool checkEndConditions(int energy, int time, const bool objectives[NUM_OBJECTIVES]) {
if(energy <=0 || time<= 0)
return true;
if (objectives[OBJ_MISSION_WON])
return true;
return false;}
void runSimulation(int& playerFloor, int& playerRoom, int& energy, int& time, int& score,char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,bool objectives[NUM_OBJECTIVES], int& emergencyTripsLeft,char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1],char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR]) {
    std::cout <<"Select starting floor (1-5) and room (1-4):";
    int startFloor,startRoom;
    if (std::cin >>startFloor>> startRoom && validateStartingRoom(startFloor, startRoom,horizontalConn)) {
    playerFloor =startFloor;
    playerRoom = startRoom;
    } else {
    playerFloor=1;
    playerRoom=1;
    }
char command[MAX_NAME_LEN];
while (true) {
bool lift2Operational=objectives[OBJ_FUSE_INSTALLED] && objectives[OBJ_LIFT_PASS];
clearScreen();
renderDashboard(playerFloor, playerRoom, energy, time, score, inventory, inventoryCount, emergencyTripsLeft);
renderAsciiBuilding(playerFloor, playerRoom);
renderRoomDetails(playerFloor, playerRoom, roomEntities, entityCounts[playerFloor - 1][playerRoom - 1]);
renderObjectivesChecklist(objectives);
std::cout<<"\nCommand: ";
if(!(std::cin >>command))
break;
if (stringEquals(command,"GO")) {
    int tf, tr;
    if (std::cin >>tf>> tr)
    if (!handleMoveCommand(tf,tr, playerFloor ,playerRoom,energy,time,horizontalConn, inventory, inventoryCount, emergencyTripsLeft, lift2Operational))
    std::cout<< "You can't move there.\n";
    } else if(stringEquals(command, "LOOK")) {
    handleInspectCommand(playerFloor, playerRoom, energy, time, roomEntities,entityCounts[playerFloor - 1][playerRoom - 1], objectives, score);
        } 
    else if(stringEquals(command, "TAKE")) {
    char item;
    if (std::cin >>item) {
        if (handleCollectCommand(item,playerFloor, playerRoom, energy, time,score, roomEntities,entityCounts[playerFloor-1][playerRoom-1], inventory, inventoryCount, objectives)) {
            if (item ==ENT_EMERGENCY_CARD)
            emergencyTripsLeft=3;}
            else
            std::cout<< "You can't collect that here.\n";
            }}
            else if (stringEquals(command, "APPLY")) {
            char item;
            if (std::cin>>item)
            if (!handleUseCommand(item, playerFloor,playerRoom, energy, time, score,inventory,inventoryCount, objectives))
                std::cout<< "You can't use that here.\n";}
            else if (stringEquals(command, "ENTER")) {
            char code[MAX_NAME_LEN];
            if (std::cin>>code)
                if(!handleUnlockCabinetCommand(code,playerFloor,playerRoom,objectives,score,roomEntities, entityCounts[playerFloor-1][playerRoom-1]))
                std::cout << "The cabinet won't open.\n";
        } else if (stringEquals(command,"ESCAPE")) {
            if (playerFloor==5 && playerRoom==2 && objectives[OBJ_PASSENGER_RESCUED] &&
                objectives[OBJ_CAT_SECURED] && objectives[OBJ_TRAIN_KEY] && objectives[OBJ_FUSE_INSTALLED]) {
                objectives[OBJ_TRAIN_PREPARED]=true;
                objectives[OBJ_MISSION_WON]=true;
                score +=SCORE_PREPARE_TRAIN +SCORE_MISSION_VICTORY;
                std::cout<<"You board the last train. VICTORY!\n";
} else
                std::cout<<"You can't board yet.\n";
        } else if (stringEquals(command,"SAVE")) {
            saveGameStateToFile("out/savegame.txt",playerFloor, playerRoom,energy,time,score,inventory, inventoryCount, objectives, emergencyTripsLeft, roomEntities, entityCounts);} 
else if(stringEquals(command, "LOAD")) {
loadGameStateFromFile("out/savegame.txt", playerFloor, playerRoom, energy, time, score,inventory, inventoryCount, objectives, emergencyTripsLeft, roomEntities, entityCounts);}
else if(stringEquals(command,"Quit")) {
break;}
if(checkEndConditions(energy,time,objectives))
break;}
bool victory=objectives[OBJ_MISSION_WON];
    if(!victory && (energy<=0||time<=0))
    objectives[OBJ_MISSION_FAILED]= true;
renderObjectivesChecklist(objectives);
std::cout<<(victory ? "\nMISSION COMPLETE\n" : "\n MISSION OVER\n");
writeGameSummaryReport("out/game_summary.txt",score,energy,time,objectives, victory);
}
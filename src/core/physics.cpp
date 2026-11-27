#include "physics.h"
#include "util.h"

bool addItem(char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount, char itemSymbol){
if (inventoryCount >= MAX_INVENTORY_CAPACITY)
return false;
inventory[inventoryCount] = itemSymbol;
inventoryCount++;
return true;
}
bool hasItem(const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount, char itemSymbol)
{
for (int i = 0; i < inventoryCount; i++){
if (inventory[i] == itemSymbol)
return true;
}
return false;
}
bool removeItem(char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount, char itemSymbol)
{
for (int i=0; i<inventoryCount; i++){
if (inventory[i]==itemSymbol){
for (int j=i; j<inventoryCount-1; j++){
inventory[j]=inventory[j+1];
}
inventoryCount--;
return true;
}
}
return false;
}
void applyResourceDelta(int& energy, int& time, int deltaEnergy, int deltaTime)
{
    energy+=deltaEnergy;
    time+=deltaTime;
}
void applyScoreDelta(int& score, int deltaScore){
    score+=deltaScore;
}
bool isDirectlyConnected(int fromF, int fromR, int toF, int toR,const char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1], char& outConnType) {
if (fromF==toF && (toR==fromR+1 || toR==fromR - 1)) {
int gap=(fromR<toR ? fromR:toR)- 1;  
char character=horizontalConn[fromF - 1][gap];     
if (character ==CONN_SOLID_WALL || character==CONN_NONE)  
return false;
outConnType = character;                             
return true;
}
if ((fromF==1 &&fromR==1&& toF==2&& toR==1)||(fromF==2 &&fromR==1 && toF==1&&toR==1)||(fromF==2 && fromR==1&& toF==3 && toR==1)||(fromF==3&&fromR==1 &&toF==2 && toR==1)||(fromF==4 && fromR==1 && toF==5 && toR==1) ||(fromF==5 && fromR==1 && toF==4 && toR==1)) {
    outConnType = CONN_DOOR;
    return true;
    }
if ((fromF==1 || fromF==2)&& (toF==1|| toF==2) &&fromF != toF&&(fromR==2 || fromR==3) && (toR==2 ||toR==3)){
    outConnType = '1';
    return true;
    }
bool fromLift2 = (fromR==4) && (fromF==2 || fromF==4 || fromF==5);
bool toLift2   = (toR==4)   && (toF==2 || toF==4 || toF==5);
if (fromLift2 && toLift2 && fromF != toF) {
    outConnType = '2';
    return true;
    }
    outConnType = CONN_NONE;
return false;
}
bool canTraverse(int targetFloor, int targetRoom, char connType,const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount,int emergencyTripsLeft, bool lift2Operational) {
(void)targetFloor;
(void)targetRoom;
switch (connType){
    case CONN_DOOR:
    case CONN_WINDOW:
    return true;
    case CONN_LOCKED_DOOR:
    return hasItem(inventory, inventoryCount, ENT_MASTER_KEY);
    case '1':
    return true;
    case '2':
    return lift2Operational || emergencyTripsLeft > 0;
    default:
    return false;
    }

}
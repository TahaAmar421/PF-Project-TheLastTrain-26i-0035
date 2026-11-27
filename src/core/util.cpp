#include "util.h"
#include <iostream> 
#include <cstring>  
int clampInt(int val, int minVal, int maxVal) {
    if (val<minVal)
    return minVal;
    if (val>maxVal)
    return maxVal;
    return val;}
void trimWhitespace(char* str) {
    if(str==nullptr)
    return;
int start=0;
while (str[start]==' '||str[start]== '\t'||str[start]=='\n'||str[start]== '\r')
start++;
int end =(int)std::strlen(str)-1;
while (end >= start && (str[end]== ' '||str[end]== '\t'||str[end]=='\n' ||str[end]== '\r'))
end--;
int i = 0;
for(int j=start; j<= end; j++)
str[i++] = str[j];
str[i] = '\0';
}
bool stringEquals(const char* a, const char* b) {
if (a== nullptr || b == nullptr)
return a==b;
int i = 0;
while (a[i]!='\0' &&b[i]!= '\0') {
    if (a[i]!= b[i])
    return false;
    i++;
    }
    return a[i] == b[i];
}
void printHeader(const char* title) {
    std::cout<<"===========================================\n";
    std::cout<<" "<<title<<"\n";
    std::cout<<"===========================================\n";
}

void clearScreen() {
    std::cout<<"\033[2J\033[H";
}

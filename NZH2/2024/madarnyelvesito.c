#include <stdio.h>
#include "debugmalloc.h"
#include <stdbool.h>

bool maganhangzo_e(char szo){
    return szo == 'a' || szo == 'e' || szo == 'i' || szo == 'u' || szo == 'o';
}

char* madarnyelv(char* string){
    int hossz = 0;
    for(int i=0;string[i]!='\0';++i){
        if(maganhangzo_e(string[i]))hossz += 3;
        else ++hossz;
    }
    char* uj = (char*)malloc((hossz+1)*sizeof(char));
    if(!uj)return NULL;
    int y = 0;
    for(int i=0;string[i]!='\0';++i){
        if(maganhangzo_e(string[i])){
            uj[y++] = string[i];
            uj[y++] = 'v';
            uj[y++] = string[i];
        }
        else{
            uj[y++] = string[i];
        }
    }
    uj[y] = '\0';
    return uj;
}

int main(){
    char string[] = "indul a kutya aludni.";
    char* uj = madarnyelv(string);
    if(!uj){
        printf("Hiba, nem sikerult memoriat foglalni.\n");
        return 0;
    }
    else printf("%s\n",uj);
    free(uj);
    return 0;
}

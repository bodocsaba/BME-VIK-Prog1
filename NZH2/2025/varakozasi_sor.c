#include <stdio.h>
#include "debugmalloc.h"
#include <stdbool.h>

typedef struct Sor{
    int elemszam;
    int* adat;
}Sor;

int hanyszor_szerepel(Sor* sor, int* szam){
    int db = 0;
    for(int i=0;i<sor->elemszam;++i){
        if(sor->adat == szam)db++;
    }
    return db;
}

bool beszur(Sor* sor, int szam){
    int* temp = (int*)malloc((sor->elemszam+1)*sizeof(int));
    if(!temp)return false;
    temp[0] = szam;
    for(int i=0;i<sor->elemszam;++i){
        temp[i+1] = sor->adat[i];
    }
    free(sor->adat);
    sor->adat = temp;
    sor->elemszam++;
    return true;
}

void kiir(Sor* sor){
    for(int i=0;i<sor->elemszam;++i)printf("%d ",sor->adat[i]);
    printf("\n");
}

void felszabadit(Sor* sor){
    free(sor->adat);
}
int main(){
    Sor sor;
    sor.adat = NULL;
    sor.elemszam = 0;
    beszur(&sor,3);
    beszur(&sor,14);
    kiir(&sor);
    free(sor.adat);
    return 0;
}

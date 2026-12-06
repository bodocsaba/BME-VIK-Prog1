#include <stdio.h>
#include "debugmalloc.h"
#include <stdbool.h>

typedef struct Halmaz{
    int adat;
    struct Halmaz* kov;
}Halmaz;

bool bennevane(Halmaz* eleje, int szam){
    Halmaz* mozgo = eleje;
    while(mozgo != NULL){
        if(mozgo->adat == szam)return true;
        mozgo = mozgo->kov;
    }
    return false;
}

Halmaz* betesz(Halmaz* eleje,int szam){
    if(bennevane(eleje,szam))return eleje;
    Halmaz* uj = (Halmaz*)malloc(sizeof(Halmaz));
    uj->adat = szam;
    uj->kov = NULL;
    if(!eleje)return uj;
    Halmaz* mozgo = eleje;
    while(mozgo->kov != NULL)mozgo = mozgo->kov;
    mozgo->kov = uj;
    return eleje;
}

Halmaz* metszet(Halmaz* h1, Halmaz* h2){
    Halmaz* mozgo = h1;
    Halmaz* h3 = NULL;
    while(mozgo != NULL){
        if(bennevane(h2, mozgo->adat)){
            h3 = betesz(h3, mozgo->adat);
        }
        mozgo = mozgo->kov;
    }
    return h3;
}

void felszabadit(Halmaz* h){
    Halmaz* mozgo = h;
    while(mozgo != NULL){
        Halmaz* kov = mozgo->kov;
        free(mozgo);
        mozgo = kov;
    }
}

void kiir(Halmaz* h){
    Halmaz* mozgo = h;
    while(mozgo != NULL){
        printf("%d ",mozgo->adat);
        mozgo = mozgo->kov;
    }
    printf("\n");
}

int main(){
    Halmaz* h1 = NULL;
    Halmaz* h2 = NULL;
    Halmaz* h3 = NULL;
    h1 = betesz(h1, 2);
    h2 = betesz(h2, 2);
    h1 = betesz(h1, 3);
    h2 = betesz(h2, 4);
    h3 = metszet(h1,h2);
    kiir(h3);
    felszabadit(h1);
    felszabadit(h2);
    felszabadit(h3);
    return 0;
}

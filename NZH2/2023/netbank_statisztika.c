#include <stdio.h>
#include "debugmalloc.h"

typedef struct Szamla{
    int szamlaszam;
    int db;
}Szamla;

typedef struct Tarolo{
    Szamla* adat;
    int meret;
}Tarolo;

int kereses(Tarolo* t, int szamlaszam){
    int bal = 0;
    int jobb = t->meret-1;
    while(bal <= jobb){
        int kozep = (bal+jobb)/2;
        if(t->adat[kozep].szamlaszam == szamlaszam)return kozep;
        else if(t->adat[kozep].szamlaszam < szamlaszam){
            bal = kozep+1;
        }
        else{
            jobb = kozep-1;
        }
    }
    return -1;
}

void bejegyzes(Tarolo* t, int szamlaszam) {
    int index = kereses(t,szamlaszam);
    if (index != -1) {
        t->adat[index].db++;
        return;
    }
    int hely = 0;
    for (int i=0;i<t->meret;++i) {
        if (t->adat[i].szamlaszam < szamlaszam) {
            hely++;
        }
    }
    Szamla* uj_adat = (Szamla*)malloc((size_t)(t->meret+1)*sizeof(Szamla));
    if (uj_adat == NULL) {
        return;
    }
    for (int i = 0;i<hely;i++) {
        uj_adat[i] = t->adat[i];
    }
    uj_adat[hely].szamlaszam = szamlaszam;
    uj_adat[hely].db = 1;
    for (int i=hely;i<t->meret;i++) {
        uj_adat[i + 1] = t->adat[i];
    }
    free(t->adat);
    t->adat = uj_adat;
    t->meret++;
}

void letrehoz(Tarolo* t){
    t->meret = 0;
    t->adat = NULL;
}

void kiir(Tarolo* t){
    for(int i=0;i<t->meret;++i){
        printf("Szamlaszam: %d db: %d\n",t->adat[i].szamlaszam, t->adat[i].db);
    }
    printf("\n");
}

int main(){
    Tarolo t;
    letrehoz(&t);
    bejegyzes(&t, 102);
    bejegyzes(&t, 101);
    bejegyzes(&t, 102);
    bejegyzes(&t, 105);
    kiir(&t);
    free(t.adat);
    return 0;
}

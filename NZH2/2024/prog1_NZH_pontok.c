#include <stdio.h>
#include "debugmalloc.h"
#include <string.h>

typedef struct Eredmenyek{
    char* kod;
    int pontszam;
    struct Eredmenyek* kov;
}Eredmenyek;

void kiir(Eredmenyek* lista){
    Eredmenyek* mozgo = lista;
    while(mozgo != NULL){
        printf("%s %d\n", mozgo->kod, mozgo->pontszam);
        mozgo = mozgo->kov;
    }
    printf("\n");
}

Eredmenyek* beszur(Eredmenyek* eleje, char* a, int b){
    Eredmenyek* uj = (Eredmenyek*)malloc(sizeof(Eredmenyek));
    int hossz = strlen(a)+1;
    uj->kod = malloc(hossz);
    uj->pontszam = b;
    strcpy(uj->kod,a);
    if(eleje == NULL){
        uj->kov = NULL;
    }
    else uj->kov = eleje;
    return uj;
}

Eredmenyek* felepit(char* fajlnev){
    Eredmenyek* eleje = NULL;
    FILE* f = fopen(fajlnev,"r");
    if(f == NULL)return NULL;
    char a[7];
    int b;
    while(fscanf(f,"%s %d",a,&b) == 2){
        eleje = beszur(eleje,a,b);
    }
    fclose(f);
    return eleje;
}

Eredmenyek* teljes(Eredmenyek* a, Eredmenyek* b){
    Eredmenyek* eleje = NULL;
    Eredmenyek* mozgo = a;
    Eredmenyek* mozgo2 = b;
    while(mozgo != NULL){
        if(mozgo->pontszam < mozgo2->pontszam){
            eleje = beszur(eleje,mozgo->kod,mozgo2->pontszam*2);
        }
        else eleje = beszur(eleje,mozgo->kod,mozgo->pontszam+mozgo2->pontszam);
        mozgo = mozgo->kov;
        mozgo2 = mozgo2->kov;
    }
    return eleje;
}

void felszabadit(Eredmenyek* lista){
    Eredmenyek* mozgo = lista;
    while(mozgo != NULL){
        Eredmenyek* kov = mozgo->kov;
        free(mozgo->kod);
        free(mozgo);
        mozgo = kov;
    }
}

int main(){
    Eredmenyek* resz1 = NULL;
    resz1 = felepit("nzh1.txt");
    Eredmenyek* resz2 = NULL;
    resz2 = felepit("nzh2.txt");
    Eredmenyek* veg = teljes(resz1,resz2);
    kiir(veg);
    felszabadit(resz1);
    felszabadit(resz2);
    felszabadit(veg);
    return 0;
}

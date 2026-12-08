#include <stdio.h>
#include <string.h>
#include "debugmalloc.h"

typedef struct Buszjarat{
    char megallo[60+1];
    struct Buszjarat* kov;
}Buszjarat;

void felszabadit(Buszjarat* lista){
    if(!lista)return;
    Buszjarat* mozgo = lista;
    while(mozgo != NULL){
        Buszjarat* kov = mozgo->kov;
        free(mozgo);
        mozgo = kov;
    }
}

Buszjarat* beolvas(char* fajlnev){
    Buszjarat* lista = NULL;
    FILE* f = fopen(fajlnev,"r");
    if(!f)return NULL;
    char szoveg[60+1];
    while(fscanf(f," %60[^\n]",szoveg) == 1){
        Buszjarat* uj = (Buszjarat*)malloc(sizeof(Buszjarat));
        if(!uj){
            felszabadit(lista);
            fclose(f);
            return NULL;
        }
        strcpy(uj->megallo,szoveg);
        uj->kov = NULL;
        if(!lista)lista = uj;
        else{
            Buszjarat* mozgo = lista;
            while(mozgo->kov != NULL)mozgo = mozgo->kov;
            mozgo->kov = uj;
        }
    }
    fclose(f);
    return lista;
}

char* atszallas(Buszjarat* a, Buszjarat* b){
    if(!a || !b)return NULL;
    Buszjarat* mozgo = a;
    while(mozgo != NULL){
        Buszjarat* mozgo2 = b;
        while(mozgo2 != NULL){
            if(strcmp(mozgo->megallo,mozgo2->megallo) == 0){
                char* talalat = (char*)malloc(strlen(mozgo->megallo)+1);
                if(!talalat)return NULL;
                strcpy(talalat,mozgo->megallo);
                return talalat;
            }
            mozgo2 = mozgo2->kov;
        }
        mozgo = mozgo->kov;
    }
    return NULL;
}

void kiir(Buszjarat* lista){
    Buszjarat* mozgo = lista;
    while(mozgo != NULL){
        printf("%s\n",mozgo->megallo);
        mozgo = mozgo->kov;
    }
    printf("\n");
}

int main(){
    Buszjarat* lista = NULL;
    Buszjarat* lista2 = NULL;
    lista  = beolvas("7E.txt");
    lista2 = beolvas("M3.txt");
    char* talalat = atszallas(lista,lista2);
    kiir(lista);
    kiir(lista2);
    if(talalat != NULL){
        printf("Atszallas: %s\n",talalat);
    }
    else printf("Nem lehet atszallni.\n");
    free(talalat);
    felszabadit(lista);
    felszabadit(lista2);
    return 0;
}

#include <stdio.h>
#include "debugmalloc.h"

typedef struct Tenyezok{
    int alap;
    int kitevo;
    struct Tenyezok* kov;
}Tenyezok;

void kiir(const Tenyezok* lista){
    if(!lista){
        printf("1\n");
        return;
    }
    const Tenyezok* mozgo = lista;
    while(mozgo->kov != NULL){
        printf("%d^%d * ",mozgo->alap,mozgo->kitevo);
        mozgo = mozgo->kov;
    }
    printf("%d^%d",mozgo->alap,mozgo->kitevo);
    printf("\n");
}

Tenyezok* hozzafuz(Tenyezok* lista, int a, int k){
    Tenyezok* uj = (Tenyezok*)malloc(sizeof(Tenyezok));
    uj->alap = a;
    uj->kitevo = k;
    uj->kov = NULL;
    if(lista == NULL)return uj;
    Tenyezok* mozgo = lista;
    while(mozgo->kov != NULL)mozgo = mozgo->kov;
    mozgo->kov = uj;
    return lista;
}

Tenyezok* LNKO(const Tenyezok* a, const Tenyezok* b){
    Tenyezok* uj_lista = NULL;
    const Tenyezok* mozgo = a;
    const Tenyezok* mozgo2 = b;
    while(mozgo != NULL && mozgo2 != NULL){
        if(mozgo->alap == mozgo2->alap){
            if(mozgo->kitevo < mozgo2->kitevo){
                uj_lista = hozzafuz(uj_lista,mozgo->alap,mozgo->kitevo);
            }
            else if(mozgo->kitevo > mozgo2->kitevo){
                uj_lista = hozzafuz(uj_lista,mozgo2->alap,mozgo2->kitevo);
            }
            else uj_lista = hozzafuz(uj_lista,mozgo->alap,mozgo->kitevo);
            mozgo = mozgo->kov;
            mozgo2 = mozgo2->kov;
        }
        else if(mozgo->alap < mozgo2->alap)mozgo = mozgo->kov;
        else mozgo2 = mozgo2->kov;
    }
    return uj_lista;
}

void felszabadit(const Tenyezok* lista){
    if(!lista)return;
    const Tenyezok* mozgo = lista;
    while(mozgo != NULL){
        Tenyezok* kov = mozgo->kov;
        free(mozgo);
        mozgo = kov;
    }
}

int main(){
    Tenyezok* lista_1 = NULL;
    Tenyezok* lista_2 = NULL;
    lista_1 = hozzafuz(lista_1, 2, 2);
    lista_1 = hozzafuz(lista_1, 3, 5);
    lista_1 = hozzafuz(lista_1, 4, 2);
    lista_2 = hozzafuz(lista_2, 3, 5);
    lista_2 = hozzafuz(lista_2, 4, 7);
    lista_2 = hozzafuz(lista_2, 5, 5);
    Tenyezok* vegleges = LNKO(lista_1,lista_2);
    kiir(vegleges);
    felszabadit(lista_1);
    felszabadit(lista_2);
    felszabadit(vegleges);
    return 0;
}

#include <stdio.h>
#include "debugmalloc.h"

typedef struct Matrix{
    int szeles;
    int magas;
    double** adat;
}Matrix;

void nullaz(Matrix* m){
    for(int i=0;i<m->magas;++i){
        for(int y=0;y<m->szeles;y++){
            m->adat[i][y] = 0.0;
        }
    }
}

void beolvas_epit(Matrix* m,char* fajlnev){
    FILE* f = fopen(fajlnev,"r");
    fscanf(f,"%d %d",&m->szeles,&m->magas);
    m->adat = (double**)malloc(m->magas * sizeof(double*));
    for (int i = 0; i < m->magas; ++i) {
        m->adat[i] = (double*)malloc(m->szeles * sizeof(double));
    }
    double szam;
    int i = 0, y = 0;
    while(fscanf(f,"%lf",&szam) == 1){
        if(y == m->szeles){
            i++;
            y = 0;
        }
        m->adat[i][y] = szam;
        y++;
    }
    fclose(f);
}

void kiir(Matrix* m){
    for(int i=0;i<m->magas;++i){
        for(int y=0;y<m->szeles;y++){
            printf("%g ",m->adat[i][y]);
        }
    }
    printf("\n");
}

void felszabadit(Matrix* m){
    for (int i = 0; i < m->magas; ++i) {
        free(m->adat[i]);
    }
    free(m->adat);
}

int main(){
    Matrix m;
    beolvas_epit(&m,"teszt.txt");
    kiir(&m);
    nullaz(&m);
    felszabadit(&m);
    return 0;
}

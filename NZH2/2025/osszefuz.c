#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "debugmalloc.h"

char* osszefuz(char** bemeno, char* masolando){
    int hossz = 0;
    int m_hossz = strlen(masolando);
    for(int i=0;bemeno[i] != NULL;++i){
        hossz += strlen(bemeno[i])+ m_hossz;
    }
    char* kimeno = (char*)malloc((hossz+1)*sizeof(char));
    kimeno[0] = '\0';
    for(int i=0;bemeno[i] != NULL;++i){
        strcat(kimeno, bemeno[i]);
        strcat(kimeno, masolando);
    }
    return kimeno;
}

int main(){
    char* bemeno[] = {"alma","korte","narancs", NULL};
    char* kimeno = osszefuz(bemeno, "!;");
    printf("%s\n",kimeno);
    free(kimeno);
    return 0;
}

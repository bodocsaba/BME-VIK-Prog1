#include <stdio.h>

int main(void) {
    typedef enum LyAllapot{alap, l, ll}LyAllapot;
    LyAllapot allapot = alap;
    int db = 0;
    int c;
    while((c = getchar()) != EOF){
        switch(allapot){
            case alap:
                if(c == 'l')allapot = l;
                break;
            case l:
                if(c == 'y'){
                    db++;
                    allapot = alap;
                }else if(c == 'l') allapot = ll;
                else allapot = alap;
                break;
            case ll:
                if(c == 'y'){
                    db += 2;
                    allapot = alap;
                }else if(c == 'l');
                else allapot = alap;
                break;
        }
    }
    printf("%d db volt.\n",db);
    return 0;
}

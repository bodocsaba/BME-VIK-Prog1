#include <stdio.h>

int main(){
    typedef enum GondolatAll{ alap, szokoz, kotojel, vege }GondolatAll;
    GondolatAll allapot = alap;
    int c;
    while((c = getchar()) != EOF){
        switch(allapot){
            case alap:
                if(c == ' ')allapot = szokoz;
                else putchar(c);
                break;
            case szokoz:
                if(c == ' ')putchar(' ');
                else if(c == '-')allapot = kotojel;
                else{
                    putchar(' ');
                    putchar(c);
                    allapot = alap;
                }
                break;
            case kotojel:
                if(c == ' ')allapot = vege;
                break;
            case vege:
                if(c == '-')allapot = alap;
                else if(c == ' ');
                else allapot = kotojel;
                break;
        }
    }
    return 0;
}

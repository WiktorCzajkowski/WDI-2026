#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

struct Punkt {
    int x;
    int y;
};

int odleglosc(struct Punkt p1, struct Punkt p2) {
    return abs(p1.x-p2.x)+abs(p1.y-p2.y);
}

int main() {
    struct Punkt p1;
    struct Punkt p2;

    while (p1.x<-1000 || p1.x>1000){
        printf("Podaj wspolrzedna x pierwszego punktu (-1000 do 1000): ");
        scanf("%d", &p1.x);
    }

    while (p1.y<-1000 || p1.y>1000){
        printf("Podaj wspolrzedna y pierwszego punktu (-1000 do 1000): ");
        scanf("%d", &p1.y);
    }



    while (p2.x<-1000 || p2.x>1000){
        printf("Podaj wspolrzedna x drugiego punktu (-1000 do 1000): ");
        scanf("%d", &p2.x);
    }

    while (p2.y<-1000 || p2.y>1000){
        printf("Podaj wspolrzedna y drugiego punktu (-1000 do 1000): ");
        scanf("%d", &p2.y);
    }


    printf("Odleglosc miejska wynosi: %d\n", odleglosc(p1, p2));

    return 0;
}
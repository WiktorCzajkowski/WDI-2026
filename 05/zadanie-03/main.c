#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


int main() {

    int liczba,pomocnicza,suma=0,iloczyn=1,cyfra;

    printf("Podaj liczbe: ");
    scanf("%d", &liczba);
    pomocnicza=liczba;

    do {
        cyfra=pomocnicza%10;
        suma=suma+cyfra;
        iloczyn=iloczyn*cyfra;
        pomocnicza=pomocnicza/10;

    } while(pomocnicza>0);

    if (suma == liczba && iloczyn == liczba) {
        printf("Liczba spelnia oba warunki\n");
    }
    else if (suma == liczba) {
        printf("Liczba spelnia warunek I\n");
    }
    else if (iloczyn == liczba) {
        printf("Liczba spelnia warunek II\n");
    }
    else {
        printf("Liczba nie spelnia zadnego warunku\n");
    }

    return 0;
}

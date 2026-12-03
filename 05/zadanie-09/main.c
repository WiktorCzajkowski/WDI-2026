#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

void wczytajMacierz(int[6][6], int wiersze, int kolumny);
void wyswietlMacierz(int[6][6], int wiersze, int kolumny);

int main() {

    int macierz[6][6];
    int wiersze=0, kolumny=0;

    while (wiersze<1 || wiersze>6){
        printf("Podaj liczbe wierszy (1-6): ");
        scanf("%d", &wiersze);
    }

    while (kolumny<1 || kolumny>6){
        printf("Podaj liczbe kolumn (1-6): ");
        scanf("%d", &kolumny);
    }

    wczytajMacierz(macierz, wiersze, kolumny);
    wyswietlMacierz(macierz, wiersze, kolumny);

    return 0;
}


void wczytajMacierz(int macierz[6][6], int wiersze, int kolumny) {

    int i,j;

    for (i=0; i<wiersze; i++) {
        for (j=0; j<kolumny; j++) {
            printf("Podaj element [%d][%d]: ",i+1,j+1);
            scanf("%d", &macierz[i][j]);
        }
    }
}


void wyswietlMacierz(int macierz[6][6], int wiersze, int kolumny) {

    int i,j; 

    printf("\nMacierz:\n");

    for (i=0; i<wiersze; i++) {
        for (j=0; j<kolumny; j++) {
            printf("%5d", macierz[i][j]);
        }
        printf("\n");
    }
}
#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

void wczytajMacierz(int macierz[6][6], int wiersze, int kolumny) {
    int i, j;

    for (i=0; i<wiersze; i++) {
        for (j=0; j<kolumny; j++) {
            printf("Podaj element [%d][%d]: ", i+1, j+1);
            scanf("%d", &macierz[i][j]);
        }
    }
}

void wyswietlMacierz(int macierz[6][6], int wiersze, int kolumny) {
    int i, j;

    printf("\nMacierz:\n");

    for (i=0; i<wiersze; i++) {
        for (j=0; j<kolumny; j++) {
            printf("%5d", macierz[i][j]);
        }
        printf("\n");
    }
}

int mnozMacierze(int A[6][6], int B[6][6], int W[6][6], int wierszeA, int kolumnyA, int wierszeB, int kolumnyB) {

    int i, j, k;

    if (kolumnyA!=wierszeB) {
        return -1;
    }

    for (i=0; i<wierszeA; i++) {
        for (j=0; j<kolumnyB; j++) {

            W[i][j]=0;
            for (k=0; k<kolumnyA; k++) {
                W[i][j]+=A[i][k]*B[k][j];
            }
        }
    }
    return 0;
}

int main() {

    int A[6][6];
    int B[6][6];
    int W[6][6];
    int wierszeA, kolumnyA;
    int wierszeB, kolumnyB;
    int wynik;

    printf("pierwsza macierz\n");

    while (wierszeA<1 || wierszeA>6){
        printf("Podaj liczbe wierszy (1-6): ");
        scanf("%d", &wierszeA);
    }

    while (kolumnyA<1 || kolumnyA>6){
        printf("Podaj liczbe kolumn (1-6): ");
        scanf("%d", &kolumnyA);
    }
    wczytajMacierz(A, wierszeA, kolumnyA);

    printf("\ndruga macierz\n");

    while (wierszeB<1 || wierszeB>6){
        printf("Podaj liczbe wierszy (1-6): ");
        scanf("%d", &wierszeB);
    }

    while (kolumnyB<1 || kolumnyB>6){
        printf("Podaj liczbe kolumn (1-6): ");
        scanf("%d", &kolumnyB);
    }
    wczytajMacierz(B, wierszeB, kolumnyB);

    printf("\nPIERWSZA MACIERZ:");
    wyswietlMacierz(A, wierszeA, kolumnyA);

    printf("\nDRUGA MACIERZ:");
    wyswietlMacierz(B, wierszeB, kolumnyB);

    wynik = mnozMacierze(A, B, W, wierszeA, kolumnyA, wierszeB, kolumnyB);

    if (wynik==-1) {
        printf("\nNie mozna pomnozyc tych macierzy!\n");
    } else {
        printf("\nWYNIK MNOZENIA:");
        wyswietlMacierz(W, wierszeA, kolumnyB);
    }

    return 0;
}
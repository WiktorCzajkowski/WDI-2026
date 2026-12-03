#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void bubble_sort(int tablica[], int rozmiar);

int main() {

    int i,j;
    int tablica [4][4];

    for(i=0; i<4; i++)
    {
        for(j=0; j<4; j++)
        {
            printf("Podaj tablica[%d][%d]: ",i,j);
            scanf(" %d", &tablica[i][j]);
        }
    }
    for(i=0; i<4; i++) {
        bubble_sort(tablica[i], 4);
    }
    for(i=0; i<4; i++)
    {
        for(j=0; j<4; j++)
        {
            printf("%3d ",tablica[i][j]);
        }
        printf("\n");
    }

    return 0;
}
void bubble_sort(int tablica[], int rozmiar) {
    int pomocnicza,i,j;

    for (i=0; i<rozmiar-1; i++) {
        for (j=0; j<rozmiar-1-i; j++) {
            if (tablica[j]>tablica[j+1]) {
                pomocnicza=tablica[j];
                tablica[j]=tablica[j+1];
                tablica[j+1]=pomocnicza;
            }
        }
    }
}
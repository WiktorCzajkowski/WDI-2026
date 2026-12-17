#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>


int main() {
    int wylosowanaLiczba;
    int liczba;
    int liczbaProb=0;

    srand(time(NULL));

    wylosowanaLiczba = rand()%100+1;

    printf("Komputer wylosowal liczbe od 1 do 100 sprobuj ja odgadnac\n");

    do {
        printf("\nPodaj liczbe: ");
        scanf("%d", &liczba);

        if (liczba<1 || liczba>100) {
            printf("Liczba poza zakresem! Podaj liczbe od 1 do 100.\n");
            continue;
        }

        liczbaProb++;

        if (liczba<wylosowanaLiczba) {
            printf("Wieksza\n");
        }
        else if (liczba>wylosowanaLiczba) {
            printf("Mniejsza\n");
        }
        else {
            printf("Odgadles liczbe\n");
            printf("Liczba wykorzystanych prob: %d\n", liczbaProb);
        }

    } while (liczba!=wylosowanaLiczba);

    return 0;
}
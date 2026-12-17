#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>


int main() {
    char kod[5];
    char proba[5];

    int i,x,y;
    int licznikKod[10];
    int licznikProba[10];

    srand(time(NULL));

    int wylosowanaLiczba = rand()%10000;

    sprintf(kod,"%04d",wylosowanaLiczba);

    printf("Odgadnij czterocyfrowy kod.\n");
    printf("Po kazdej probie otrzymasz podpowiedz X | Y.\n");

    do {
        x=0;
        y=0;

        for (i=0; i<10; i++) {
            licznikKod[i]=0;
            licznikProba[i]=0;
        }

        printf("\nPodaj kod (4 cyfry): ");
        scanf("%4s", proba);

        for (i=0; i<4; i++) {
            if (kod[i] == proba[i]) {
                x++;
            }
            else {
                licznikKod[kod[i]-'0']++;
                licznikProba[proba[i]-'0']++;
            }
        }

        for (i=0; i<10; i++) {
            if (licznikKod[i]<licznikProba[i]) {
                y+=licznikKod[i];
            }
            else {
                y+=licznikProba[i];
            }
        }

        printf("Podpowiedz: %d | %d\n",x,y);

        if (x==4) {
            printf("\nTRAFIONO!\n");
            printf("Otworzyles sejf!\n");
        }

    } while (x!=4);

    return 0;
}
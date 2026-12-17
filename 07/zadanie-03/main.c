#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>


int main() {
    int odwazniki[4] = {1, 3, 9, 27};

    int masa;
    int i, j;
    int ustawienie;
    int liczbaUzytych;

    int sumaLewa;
    int sumaPrawa;

    int najlepszaLewa[4];
    int najlepszaPrawa[4];

    int liczbaLewa;
    int liczbaPrawa;

    int najlepszaLiczbaUzytych=5;
    int znaleziono=0;

    int aktualneUstawienie[4];

    printf("Podaj mase przedmiotu (1-40): ");
    scanf("%d", &masa);

    if (masa<1 || masa>40) {
        printf("Nieprawidlowa masa przedmiotu.\n");
        return 0;
    }

    for (ustawienie=0; ustawienie<81; ustawienie++) {

        j=ustawienie;

        sumaLewa=masa;
        sumaPrawa=0;

        liczbaUzytych=0;

        liczbaLewa=0;
        liczbaPrawa=0;

        for (i=0; i<4; i++) {

            aktualneUstawienie[i]=j%3;
            j=j/3;

            if (aktualneUstawienie[i]==1) {
                sumaLewa+=odwazniki[i];
                liczbaUzytych++;
                liczbaLewa++;
            }
            else if (aktualneUstawienie[i]==2) {
                sumaPrawa+=odwazniki[i];
                liczbaUzytych++;
                liczbaPrawa++;
            }
        }

        if (sumaLewa==sumaPrawa) {

            if (liczbaUzytych<najlepszaLiczbaUzytych) {

                najlepszaLiczbaUzytych=liczbaUzytych;

                liczbaLewa=0;
                liczbaPrawa=0;

                for (i=0; i<4; i++) {

                    if (aktualneUstawienie[i]==1) {
                        najlepszaLewa[liczbaLewa]=odwazniki[i];
                        liczbaLewa++;
                    }
                    else if (aktualneUstawienie[i]==2) {
                        najlepszaPrawa[liczbaPrawa]=odwazniki[i];
                        liczbaPrawa++;
                    }
                }

                najlepszaLewa[3]=liczbaLewa;
                najlepszaPrawa[3]=liczbaPrawa;

                znaleziono=1;
            }
        }
    }

    if (znaleziono==1) {

        printf("\nLewa: ");

        if (najlepszaLewa[3]==0) {
            printf("brak");
        }
        else {
            for (i=0; i<najlepszaLewa[3]; i++) {
                printf("%d", najlepszaLewa[i]);

                if (i<najlepszaLewa[3]-1) {
                    printf(", ");
                }
            }
        }

        printf("\nPrawa: ");

        if (najlepszaPrawa[3]==0) {
            printf("brak");
        }
        else {
            for (i=0; i<najlepszaPrawa[3]; i++) {
                printf("%d", najlepszaPrawa[i]);

                if (i<najlepszaPrawa[3]-1) {
                    printf(", ");
                }
            }
        }

        printf("\nLiczba odwaznikow: %d\n", najlepszaLiczbaUzytych);
    }
    else {
        printf("Nie znaleziono rozwiazania.\n");
    }

    return 0;
}
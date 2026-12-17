#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

int main() {
    int tablica[12];
    int najlepszaGrupa[6];
    int aktualnaGrupa[6];

    int n;
    int i, j;
    int suma = 0;
    int sumaGrupy;
    int liczbaElementow;

    int maska;
    int liczbaMasek;

    int znaleziono=0;
    int lepsza;

    printf("Podaj parzysta liczbe n w zakresie od 2 do 12: ");
    scanf("%d", &n);

    if (n<2 || n>12 || n%2!=0) {
        printf("brak\n");
        return 0;
    }
    printf("Podaj %d liczb calkowitych od 1 do 30\n",n);
    for (i=0; i<n; i++) {
        scanf("%d", &tablica[i]);
        suma+=tablica[i];
    }

    liczbaMasek=1<<n;

    for (maska=0; maska<liczbaMasek; maska++) {

        if ((maska&1)==0) {
            continue;
        }

        sumaGrupy=0;
        liczbaElementow=0;

        for (i=0; i<n; i++) {

            if (maska&(1<<i)) {
                aktualnaGrupa[liczbaElementow]=i+1;
                liczbaElementow++;
                sumaGrupy+=tablica[i];
            }
        }

        if (liczbaElementow!=n/2) {
            continue;
        }

        if (sumaGrupy*2!=suma) {
            continue;
        }

        lepsza=0;

        if (znaleziono==0) {
            lepsza=1;
        }
        else {

            for (i=0; i<liczbaElementow; i++) {

                if (aktualnaGrupa[i]<najlepszaGrupa[i]) {
                    lepsza=1;
                    break;
                }

                if (aktualnaGrupa[i]>najlepszaGrupa[i]) {
                    break;
                }
            }
        }

        if (lepsza==1) {

            for (i=0; i<liczbaElementow; i++) {
                najlepszaGrupa[i]=aktualnaGrupa[i];
            }
            znaleziono=1;
        }
    }

    if (znaleziono==1) {

        for (i=0; i<n/2; i++) {

            printf("%d", najlepszaGrupa[i]);

            if (i<n/2-1) {
                printf(" ");
            }
        }

        printf("\n");
    }
    else {
        printf("brak\n");
    }

    return 0;
}
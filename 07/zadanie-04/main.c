#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

int symuluj(int n, int k, int odpadajacy[]) {
    int obecni[31];
    int i;
    int pozostalo=n;
    int aktualna=0;
    int licznik;
    int numer=0;

    for (i=0; i<n; i++) {
        obecni[i]=1;
    }

    while (pozostalo>1) {

        licznik=0;


        while (licznik<k) {

            if (obecni[aktualna]==1) {
                licznik++;
            }

            if (licznik<k) {
                aktualna++;

                if (aktualna==n) {
                    aktualna=0;
                }
            }
        }

        obecni[aktualna]=0;

        odpadajacy[numer]=aktualna+1;
        numer++;

        pozostalo--;

        aktualna++;

        if (aktualna==n) {
            aktualna=0;
        }
    }

    for (i=0; i<n; i++) {
        if (obecni[i]==1) {
            return i+1;
        }
    }

    return -1;
}

int main() {
    int n, cel;
    int k;
    int zwyciezca;
    int i;

    int odpadajacy[30];

    scanf("%d %d", &n, &cel);

    if (n<2 || n>30 || cel<1 || cel>n) {
        printf("brak\n");
        return 0;
    }

    for (k=1; k<=n; k++) {

        zwyciezca = symuluj(n, k, odpadajacy);

        if (zwyciezca==cel) {

            printf("Krok: %d\n", k);

            printf("Odpadaja:");

            for (i=0; i<n-1; i++) {
                printf(" %d", odpadajacy[i]);
            }

            printf("\n");

            printf("Pozostaje: %d\n", zwyciezca);

            return 0;
        }
    }

    printf("brak\n");

    return 0;
}
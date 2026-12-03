#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

int main() {

    int tablica[3][3][3][3][3];
    int i,j,k,l,m;
    int wybor;
    int zbior,zestaw,kostka,warstwa,wiersz;
    int nowaWartosc;

    for (i=0; i<3; i++) {
        for (j=0; j<3; j++) {
            for (k=0; k<3; k++) {
                for (l=0; l<3; l++) {
                    for (m=0; m<3; m++) {
                        tablica[i][j][k][l][m]=0;
                    }
                }
            }
        }
    }

    do {
        printf("\n===== MENU =====\n");
        printf("1. Wyswietl cala tablice\n");
        printf("2. Wyswietl wybrana warstwe\n");
        printf("3. Edytuj wartosc\n");
        printf("0. Zakoncz program\n");
        printf("Wybierz opcje: ");
        scanf("%d", &wybor);

        switch(wybor){
            case 1:
                for (i=0; i<3; i++) {
                    printf("\nZBIOR %d\n", i+1);

                    for (j=0; j<3; j++) {
                        printf("\n  ZESTAW %d\n", j+1);

                        for (k=0; k<3; k++) {
                            printf("    KOSTKA %d\n", k+1);

                            for (l=0; l<3; l++) {
                                printf("      WARSTWA %d: ", l+1);

                                for (m=0; m<3; m++) {
                                    printf("%d ",
                                        tablica[i][j][k][l][m]);
                                }
                                printf("\n");
                            }
                        }
                    }
                }
                break;

            case 2:
                printf("Podaj numer ZBIORU (1-3): ");
                scanf("%d", &zbior);

                printf("Podaj numer ZESTAWU (1-3): ");
                scanf("%d", &zestaw);

                printf("Podaj numer KOSTKI (1-3): ");
                scanf("%d", &kostka);

                printf("Podaj numer WARSTWY (1-3): ");
                scanf("%d", &warstwa);

                if (zbior>=1 && zbior<=3 &&
                    zestaw>=1 && zestaw<=3 &&
                    kostka>=1 && kostka<=3 &&
                    warstwa>=1 && warstwa<=3) {

                    printf("\nWybrana WARSTWA:\n");

                    for (m=0; m<3; m++) {
                        printf("%d ",
                            tablica[zbior-1][zestaw-1]
                                   [kostka-1][warstwa-1][m]);
                    }

                    printf("\n");
                } else {
                    printf("Nieprawidlowy numer!\n");
                }
                break;

            case 3:
                printf("Podaj numer ZBIORU (1-3): ");
                scanf("%d", &zbior);

                printf("Podaj numer ZESTAWU (1-3): ");
                scanf("%d", &zestaw);

                printf("Podaj numer KOSTKI (1-3): ");
                scanf("%d", &kostka);

                printf("Podaj numer WARSTWY (1-3): ");
                scanf("%d", &warstwa);

                printf("Podaj numer WIERSZA (1-3): ");
                scanf("%d", &wiersz);

                if (zbior>=1 && zbior<=3 &&
                    zestaw >= 1 && zestaw <= 3 &&
                    kostka >= 1 && kostka <= 3 &&
                    warstwa >= 1 && warstwa <= 3 &&
                    wiersz >= 1 && wiersz <= 3) {

                    printf("Podaj nowa wartosc: ");
                    scanf("%d", &nowaWartosc);

                    tablica[zbior-1][zestaw-1]
                           [kostka-1][warstwa-1]
                           [wiersz-1]=nowaWartosc;

                    printf("Wartosc zostala zmieniona!\n");
                } else {
                    printf("Nieprawidlowy numer!\n");
                }
                break;

            case 0:
                printf("Koniec programu.\n");
                break;

            default:
                printf("Nie ma takiej opcji!\n");
        }
    }while(wybor!=0);

    return 0;
}

#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

int main() {
    int macierz[3][3];
    int i,j;

    printf("Podaj 9 liczb:\n");

    for (i=0; i<3; i++) {
        for (j=0; j<3; j++) {
            printf("Podaj element [%d][%d]: ", i, j);
            scanf("%d", &macierz[i][j]);
        }
    }

    printf("\nTranspozycja macierzy:\n");

    for (i=0; i<3; i++) {
        for (j=0; j<3; j++) {
            printf("%5d", macierz[j][i]);
        }
        printf("\n");
    }

    return 0;
}
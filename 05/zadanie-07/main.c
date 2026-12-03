#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

int main() {

    int tablica[10][10][10];
    int i, j, k;
    srand(time(NULL));
    
    for (i=0; i<10; i++) {
        for (j=0; j<10; j++) {
            for (k=0; k<10; k++) {
                tablica[i][j][k]=rand()%10;
            }
        }
    }

    for (i=0; i<10; i++) {
        printf("\nWarstwa %d:\n", i+1);

        for (j=0; j<10; j++) {
            for (k=0; k<10; k++) {
                printf("| %d ", tablica[i][j][k]);
            }
            printf("|\n");
        }
    }

    return 0;
}

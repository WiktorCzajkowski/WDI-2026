#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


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

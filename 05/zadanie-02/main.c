#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


int main() {

    int liczba,i=0;
    char tab[20];

    printf("Podaj liczbe: ");
    scanf("%d", &liczba);

    while(liczba>0){
        tab[i]=liczba%10+'0';
        liczba=liczba/10;
        i++;
    }
    tab[i]='\0';
    for (i=20;i>=0;i--) {
        if (tab[i]>'0' && tab[i]<'9') {
            printf("%c",tab[i]);
        }
    }
    return 0;
}

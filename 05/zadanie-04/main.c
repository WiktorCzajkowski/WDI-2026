#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


int main() {

    char slowo[21];
    int licznik = 0, i;

    printf("Podaj slowo (maksymalnie 20 znakow): ");
    scanf("%20s", slowo);

    for (i=0; slowo[i]!='\0'; i++) {
        char znak=tolower((unsigned char)slowo[i]);

        if (znak=='a' || znak=='e' || znak=='i' || znak=='o' || znak=='u' || znak=='y') {
            licznik++;
            }
    }

    printf("Liczba samoglosek: %d\n", licznik);

    return 0;
}

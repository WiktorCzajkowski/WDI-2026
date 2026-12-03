#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


int main() {

    int liczba1,liczba2,pom1,pom2,odwrocona=0;
    printf("Podaj 1 liczbe: ");
    scanf("%d", &liczba1);

    printf("Podaj 2 liczbe: ");
    scanf("%d", &liczba2);

    pom1 = liczba1;
    while (pom1>0) {
        pom2 = pom1%10;
        odwrocona = odwrocona*10+pom2;
        pom1 = pom1/10;
    }
    if (odwrocona == liczba2) {
        printf("Liczby %d i %d sa lustrzane",liczba1,liczba2);
    }else {
        printf("Liczby %d i %d nie sa lustrzane",liczba1,liczba2);
    }
    return 0;
}

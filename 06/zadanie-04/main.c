#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

enum Kategoria {
    TRAMPKARZ,
    JUNIOR,
    SENIOR
};

enum StanMeczu {
    ZAPLANOWANY,
    ROZEGRANY,
    ODWOLANY
};

enum Rezultat {
    WYGRANA,
    PRZEGRANA,
    REMIS
};


struct Pilkarz {
    char imie[30];
    char nazwisko[30];
    int wiek;
    enum Kategoria kategoria;
    int aktywny;
};

struct Druzyna {
    char nazwa[30];
    enum Kategoria kategoria;
    int pilkarze[5];
    int liczbaPilkarzy;
    int aktywna;
};

struct WynikMeczu {
    int gole1;
    int gole2;
};

struct Mecz {
    int druzyna1;
    int druzyna2;
    enum StanMeczu stan;
    union {
        struct WynikMeczu wynik;
        char powod[100];
    } dane;
    enum Rezultat rezultat1;
};

struct Liga {
    char nazwa[30];
    enum Kategoria kategoria;
    int aktywna;
    int druzyny[4];
    int liczbaDruzyn;
};


struct Pilkarz pilkarze[20];
struct Druzyna druzyny[4];
struct Mecz mecze[6];
struct Liga liga;

int liczbaMeczow=0;


const char* nazwaKategorii(enum Kategoria kategoria);
int ustalKategorie(int wiek, enum Kategoria *kategoria);
int znajdzWolnegoPilkarza();
int znajdzWolnaDruzyne();
int znajdzDruzynePilkarza(int numerPilkarza);

void dodajPilkarza();
void wyswietlPilkarzy();
void edytujPilkarza();
void usunPilkarza();

void utworzDruzyne();
void wyswietlDruzyny();
void dodajPilkarzaDoDruzyny();
void usunPilkarzaZDruzyny();

void utworzLige();

void generujMecze();
void rozegrajMecz();
void odwolajMecz();
void wyswietlMecze();


const char* nazwaKategorii(enum Kategoria kategoria) {
    switch (kategoria) {
        case TRAMPKARZ:
            return "TRAMPKARZ";

        case JUNIOR:
            return "JUNIOR";

        case SENIOR:
            return "SENIOR";

        default:
            return "NIEZNANA";
    }
}



int ustalKategorie(int wiek, enum Kategoria *kategoria) {
    if (wiek>=10 && wiek<=14) {
        *kategoria=TRAMPKARZ;
        return 1;
    }

    if (wiek>=15 && wiek<=18) {
        *kategoria=JUNIOR;
        return 1;
    }

    if (wiek>=19) {
        *kategoria=SENIOR;
        return 1;
    }

    return 0;
}



int znajdzWolnegoPilkarza() {
    int i;

    for (i=0; i<20; i++) {
        if (pilkarze[i].aktywny==0) {
            return i;
        }
    }

    return -1;
}


int znajdzWolnaDruzyne() {
    int i;

    for (i=0; i<4; i++) {
        if (druzyny[i].aktywna==0) {
            return i;
        }
    }

    return -1;
}


int znajdzDruzynePilkarza(int numerPilkarza) {
    int i, j;

    for (i=0; i<4; i++) {
        if (druzyny[i].aktywna==1) {
            for (j=0; j<druzyny[i].liczbaPilkarzy; j++) {
                if (druzyny[i].pilkarze[j]==numerPilkarza) {
                    return i;
                }
            }
        }
    }

    return -1;
}


void dodajPilkarza() {
    int miejsce;
    int wiek;

    enum Kategoria kategoria;

    char imie[30];
    char nazwisko[30];

    miejsce = znajdzWolnegoPilkarza();

    if (miejsce==-1) {
        printf("Brak wolnych miejsc na liscie pilkarzy.\n");
        return;
    }

    printf("Podaj imie: ");
    scanf("%29s", imie);

    printf("Podaj nazwisko: ");
    scanf("%29s", nazwisko);

    printf("Podaj wiek: ");
    scanf("%d", &wiek);

    if (ustalKategorie(wiek, &kategoria)==0) {
        printf("Nieprawidlowy wiek. Minimalny wiek to 10 lat.\n");
        return;
    }

    strcpy(pilkarze[miejsce].imie, imie);
    strcpy(pilkarze[miejsce].nazwisko, nazwisko);

    pilkarze[miejsce].wiek=wiek;
    pilkarze[miejsce].kategoria=kategoria;
    pilkarze[miejsce].aktywny=1;

    printf("Dodano pilkarza.\n");
}



void wyswietlPilkarzy() {
    int i;

    printf("\n--- LISTA PILKARZY ---\n");

    for (i=0; i<20; i++) {
        if (pilkarze[i].aktywny==1) {
            printf("%d. %s %s, wiek: %d, kategoria: %s\n",
                   i+1,
                   pilkarze[i].imie,
                   pilkarze[i].nazwisko,
                   pilkarze[i].wiek,
                   nazwaKategorii(pilkarze[i].kategoria));
        }
    }
}



void edytujPilkarza() {
    int numer;
    int wiek;
    int numerDruzyny;

    enum Kategoria kategoria;

    char imie[30];
    char nazwisko[30];

    wyswietlPilkarzy();

    printf("Podaj numer pilkarza do edycji: ");
    scanf("%d", &numer);

    numer--;

    if (numer<0 || numer>=20 ||
        pilkarze[numer].aktywny==0) {
        printf("Nieprawidlowy numer pilkarza.\n");
        return;
    }

    printf("Podaj nowe imie: ");
    scanf("%29s", imie);

    printf("Podaj nowe nazwisko: ");
    scanf("%29s", nazwisko);

    printf("Podaj nowy wiek: ");
    scanf("%d", &wiek);

    if (ustalKategorie(wiek, &kategoria)==0) {
        printf("Nieprawidlowy wiek. Dane nie zostaly zmienione.\n");
        return;
    }

    numerDruzyny = znajdzDruzynePilkarza(numer);

    if (numerDruzyny!=-1 && druzyny[numerDruzyny].kategoria!=kategoria) {
        printf("Nie mozna zmienic kategorii pilkarza.\n");
        return;
    }

    strcpy(pilkarze[numer].imie, imie);
    strcpy(pilkarze[numer].nazwisko, nazwisko);

    pilkarze[numer].wiek=wiek;
    pilkarze[numer].kategoria=kategoria;

    printf("Dane pilkarza zostaly zmienione.\n");
}



void usunPilkarza() {
    int numer;
    int numerDruzyny;

    wyswietlPilkarzy();

    printf("Podaj numer pilkarza do usuniecia: ");
    scanf("%d", &numer);

    numer--;

    if (numer<0 || numer>=20 ||
        pilkarze[numer].aktywny==0) {
        printf("Nieprawidlowy numer pilkarza.\n");
        return;
    }

    numerDruzyny=znajdzDruzynePilkarza(numer);

    if (numerDruzyny!=-1) {
        printf("Najpierw usun pilkarza z druzyny.\n");
        return;
    }

    pilkarze[numer].aktywny=0;

    printf("Pilkarz zostal usuniety.\n");
}



void utworzDruzyne() {
    int miejsce;
    int wybor;

    enum Kategoria kategoria;

    char nazwa[30];

    miejsce=znajdzWolnaDruzyne();

    if (miejsce==-1) {
        printf("Osiagnieto limit 4 druzyn.\n");
        return;
    }

    printf("Podaj nazwe druzyny: ");
    scanf("%29s", nazwa);

    printf("Wybierz kategorie:\n");
    printf("1. TRAMPKARZ (10-14 lat)\n");
    printf("2. JUNIOR (15-18 lat)\n");
    printf("3. SENIOR (19+ lat)\n");
    printf("Wybor: ");

    scanf("%d", &wybor);

    if (wybor<1 || wybor>3) {
        printf("Nieprawidlowa kategoria.\n");
        return;
    }

    kategoria=(enum Kategoria)(wybor-1);

    if (liga.aktywna==1 && liga.kategoria!=kategoria) {
        printf("Druzyna musi nalezec do kategorii ligi.\n");
        return;
    }

    strcpy(druzyny[miejsce].nazwa, nazwa);

    druzyny[miejsce].kategoria=kategoria;
    druzyny[miejsce].liczbaPilkarzy=0;
    druzyny[miejsce].aktywna=1;

    printf("Utworzono druzyne.\n");
}



void wyswietlDruzyny() {
    int i, j;
    int numerPilkarza;

    printf("\n--- LISTA DRUZYN ---\n");

    for (i=0; i<4; i++) {
        if (druzyny[i].aktywna==1) {
            printf("\n%d. %s\n", i+1, druzyny[i].nazwa);

            printf("Kategoria: %s\n", nazwaKategorii(druzyny[i].kategoria));

            printf("Pilkarze:\n");

            if (druzyny[i].liczbaPilkarzy==0) {
                printf("Brak pilkarzy.\n");
            }

            for (j=0; j<druzyny[i].liczbaPilkarzy; j++) {
                numerPilkarza=druzyny[i].pilkarze[j];

                printf("- %s %s\n", pilkarze[numerPilkarza].imie, pilkarze[numerPilkarza].nazwisko);
            }
        }
    }
}


void dodajPilkarzaDoDruzyny() {
    int numerDruzyny;
    int numerPilkarza;

    wyswietlDruzyny();

    printf("Podaj numer druzyny: ");
    scanf("%d", &numerDruzyny);

    numerDruzyny--;

    if (numerDruzyny<0 || numerDruzyny>=4 || druzyny[numerDruzyny].aktywna==0) {
        printf("Nieprawidlowy numer druzyny.\n");
        return;
    }

    wyswietlPilkarzy();

    printf("Podaj numer pilkarza: ");
    scanf("%d", &numerPilkarza);

    numerPilkarza--;

    if (numerPilkarza<0 || numerPilkarza>=20 || pilkarze[numerPilkarza].aktywny==0) {
        printf("Nieprawidlowy numer pilkarza.\n");
        return;
    }

    if (pilkarze[numerPilkarza].kategoria!=druzyny[numerDruzyny].kategoria) {
        printf("Pilkarz ma inna kategorie wiekowa.\n");
        return;
    }

    if (znajdzDruzynePilkarza(numerPilkarza)!=-1) {
        printf("Pilkarz nalezy juz do jakiejs druzyny.\n");
        return;
    }

    if (druzyny[numerDruzyny].liczbaPilkarzy>=5) {
        printf("Druzyna ma juz 5 pilkarzy.\n");
        return;
    }

    druzyny[numerDruzyny].pilkarze[druzyny[numerDruzyny].liczbaPilkarzy]=numerPilkarza;

    druzyny[numerDruzyny].liczbaPilkarzy++;

    printf("Dodano pilkarza do druzyny.\n");
}



void usunPilkarzaZDruzyny() {
    int numerDruzyny;
    int numerPilkarza;
    int i;
    int pozycja=-1;

    wyswietlDruzyny();

    printf("Podaj numer druzyny: ");
    scanf("%d", &numerDruzyny);

    numerDruzyny--;

    if (numerDruzyny<0 || numerDruzyny>=4 || druzyny[numerDruzyny].aktywna==0) {
        printf("Nieprawidlowy numer druzyny.\n");
        return;
    }

    wyswietlPilkarzy();

    printf("Podaj numer pilkarza do usuniecia: ");
    scanf("%d", &numerPilkarza);

    numerPilkarza--;

    for (i=0; i<druzyny[numerDruzyny].liczbaPilkarzy; i++) {
        if (druzyny[numerDruzyny].pilkarze[i]==numerPilkarza) {
            pozycja=i;
            break;
        }
    }

    if (pozycja==-1) {
        printf("Ten pilkarz nie nalezy do tej druzyny.\n");
        return;
    }

    for (i=pozycja; i<druzyny[numerDruzyny].liczbaPilkarzy-1; i++) {
        druzyny[numerDruzyny].pilkarze[i]=druzyny[numerDruzyny].pilkarze[i+1];
    }

    druzyny[numerDruzyny].liczbaPilkarzy--;

    printf("Usunieto pilkarza z druzyny.\n");
}



void utworzLige() {
    int wybor;
    int i;

    if (liga.aktywna==1) {
        printf("Liga zostala juz utworzona.\n");
        return;
    }

    printf("Podaj nazwe ligi: ");
    scanf("%29s", liga.nazwa);

    printf("Wybierz kategorie ligi:\n");
    printf("1. TRAMPKARZ\n");
    printf("2. JUNIOR\n");
    printf("3. SENIOR\n");
    printf("Wybor: ");

    scanf("%d", &wybor);

    if (wybor<1 || wybor>3) {
        printf("Nieprawidlowa kategoria.\n");
        return;
    }

    liga.kategoria=(enum Kategoria)(wybor-1);
    liga.liczbaDruzyn=0;

    for (i=0; i<4; i++) {
        if (druzyny[i].aktywna==1 && druzyny[i].kategoria==liga.kategoria) {
            liga.druzyny[liga.liczbaDruzyn]=i;
            liga.liczbaDruzyn++;
        }
    }

    liga.aktywna=1;

    printf("Utworzono lige: %s\n", liga.nazwa);
    printf("Kategoria: %s\n", nazwaKategorii(liga.kategoria));
    printf("Liczba druzyn: %d\n", liga.liczbaDruzyn);
}



void generujMecze() {
    int i, j;
    int kolejnosc[4];
    int temp;
    int a, b;

    if (liga.aktywna==0) {
        printf("Najpierw utworz lige.\n");
        return;
    }

    if (liczbaMeczow>0) {
        printf("Mecze zostaly juz wygenerowane.\n");
        return;
    }

    if (liga.liczbaDruzyn<2) {
        printf("Potrzeba co najmniej 2 druzyn.\n");
        return;
    }

    for (i=0; i<liga.liczbaDruzyn; i++) {
        kolejnosc[i]=liga.druzyny[i];
    }


    for (i=liga.liczbaDruzyn-1; i>0; i--) {
        j=rand()%(i+1);

        temp=kolejnosc[i];
        kolejnosc[i]=kolejnosc[j];
        kolejnosc[j]=temp;
    }

    for (i=0; i<liga.liczbaDruzyn; i++) {
        for (j=i+1; j<liga.liczbaDruzyn; j++) {
            a=kolejnosc[i];
            b=kolejnosc[j];

            if (liczbaMeczow<6) {
                mecze[liczbaMeczow].druzyna1=a;
                mecze[liczbaMeczow].druzyna2=b;
                mecze[liczbaMeczow].stan=ZAPLANOWANY;
                liczbaMeczow++;
            }
        }
    }

    printf("Wygenerowano %d meczow.\n", liczbaMeczow);
}



void wyswietlMecze() {
    int i;
    int d1, d2;

    printf("\n--- TERMINARZ I WYNIKI ---\n");

    if (liczbaMeczow==0) {
        printf("Brak wygenerowanych meczow.\n");
        return;
    }

    for (i=0; i<liczbaMeczow; i++) {
        d1=mecze[i].druzyna1;
        d2=mecze[i].druzyna2;

        printf("\nMecz %d: %s - %s\n", i+1, druzyny[d1].nazwa, druzyny[d2].nazwa);

        if (mecze[i].stan==ZAPLANOWANY) {
            printf("Stan: ZAPLANOWANY\n");
        }
        else if (mecze[i].stan==ROZEGRANY) {
            printf("Stan: ROZEGRANY\n");

            printf("Wynik: %d : %d\n", mecze[i].dane.wynik.gole1, mecze[i].dane.wynik.gole2);

            if (mecze[i].rezultat1==WYGRANA) {
                printf("Pierwsza druzyna: WYGRANA\n");
            }
            else if (mecze[i].rezultat1==PRZEGRANA) {
                printf("Pierwsza druzyna: PRZEGRANA\n");
            }
            else {
                printf("Pierwsza druzyna: REMIS\n");
            }
        }
        else if (mecze[i].stan==ODWOLANY) {
            printf("Stan: ODWOLANY\n");
            printf("Powod: %s\n", mecze[i].dane.powod);
        }
    }
}



void rozegrajMecz() {
    int numer;
    int gole1, gole2;

    wyswietlMecze();

    if (liczbaMeczow==0) {
        return;
    }

    printf("Podaj numer meczu: ");
    scanf("%d", &numer);

    numer--;

    if (numer<0 || numer>=liczbaMeczow) {
        printf("Nieprawidlowy numer meczu.\n");
        return;
    }

    if (mecze[numer].stan!=ZAPLANOWANY) {
        printf("Ten mecz nie jest zaplanowany.\n");
        return;
    }

    printf("Podaj gole pierwszej druzyny: ");
    scanf("%d", &gole1);

    printf("Podaj gole drugiej druzyny: ");
    scanf("%d", &gole2);

    if (gole1<0 || gole2<0) {
        printf("Liczba goli nie moze byc ujemna.\n");
        return;
    }

    mecze[numer].dane.wynik.gole1=gole1;
    mecze[numer].dane.wynik.gole2=gole2;

    mecze[numer].stan=ROZEGRANY;

    if (gole1>gole2) {
        mecze[numer].rezultat1=WYGRANA;
    }
    else if (gole1<gole2) {
        mecze[numer].rezultat1=PRZEGRANA;
    }
    else {
        mecze[numer].rezultat1=REMIS;
    }

    printf("Zapisano wynik meczu.\n");
}


void odwolajMecz() {
    int numer;

    wyswietlMecze();

    if (liczbaMeczow==0) {
        return;
    }

    printf("Podaj numer meczu: ");
    scanf("%d", &numer);

    numer--;

    if (numer<0 || numer>=liczbaMeczow) {
        printf("Nieprawidlowy numer meczu.\n");
        return;
    }

    if (mecze[numer].stan!=ZAPLANOWANY) {
        printf("Mozna odwolac tylko zaplanowany mecz.\n");
        return;
    }

    printf("Podaj powod odwolania: ");
    scanf(" %99[^\n]", mecze[numer].dane.powod);

    mecze[numer].stan=ODWOLANY;

    printf("Mecz zostal odwolany.\n");
}

int main() {
    int wybor;

    srand((unsigned int)time(NULL));

    do {
        printf("\n========== SYSTEM LIGI PILKARSKIEJ ==========\n");

        printf("1. Dodaj pilkarza\n");
        printf("2. Wyswietl pilkarzy\n");
        printf("3. Edytuj pilkarza\n");
        printf("4. Usun pilkarza\n");

        printf("5. Utworz druzyne\n");
        printf("6. Wyswietl druzyny\n");
        printf("7. Dodaj pilkarza do druzyny\n");
        printf("8. Usun pilkarza z druzyny\n");

        printf("9. Utworz lige\n");
        printf("10. Generuj mecze\n");
        printf("11. Rozegraj mecz - wpisz wynik\n");
        printf("12. Odwolaj mecz\n");
        printf("13. Wyswietl terminarz i wyniki\n");

        printf("0. Zakoncz program\n");

        printf("=============================================\n");

        printf("Wybierz opcje: ");
        scanf("%d", &wybor);

        switch (wybor) {
            case 1:
                dodajPilkarza();
                break;

            case 2:
                wyswietlPilkarzy();
                break;

            case 3:
                edytujPilkarza();
                break;

            case 4:
                usunPilkarza();
                break;

            case 5:
                utworzDruzyne();
                break;

            case 6:
                wyswietlDruzyny();
                break;

            case 7:
                dodajPilkarzaDoDruzyny();
                break;

            case 8:
                usunPilkarzaZDruzyny();
                break;

            case 9:
                utworzLige();
                break;

            case 10:
                generujMecze();
                break;

            case 11:
                rozegrajMecz();
                break;

            case 12:
                odwolajMecz();
                break;

            case 13:
                wyswietlMecze();
                break;

            case 0:
                printf("Koniec programu.\n");
                break;

            default:
                printf("Nieprawidlowa opcja.\n");
        }

    } while (wybor!=0);

    return 0;
}
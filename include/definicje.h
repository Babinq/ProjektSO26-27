#ifndef DEFINICJE_H
#define DEFINICJE_H

#include <cstdio>
#include <cstdlib>
#include <cerrno>
#include <sys/types.h>

#define TYP_ZADANIE 1
#define TYP_ZWROT 2
#define TYP_KONIEC 3

#define TYP_ZGLOSZENIE 1
#define TYP_PO_KONTROLI 2
#define TYP_KONIEC_KONTROLI 3

#define KOBIETA 0
#define MEZCZYZNA 1

#define MAKS_ZWIEDZAJACYCH 200
#define LICZBA_STANOWISK 2
#define MIEJSC_NA_STANOWISKU 3
#define MAKS_PRZEPUSZCZEN 5
#define WIEK_DOROSLY 18
#define MAKS_BAGAZ_DL 55
#define MAKS_BAGAZ_SZER 35
#define MAKS_BAGAZ_WYS 20
#define PROCENT_DUZY_BAGAZ 15

struct Komunikat {
    long mtype;
    pid_t nadawca;
    int wiek;
    int obywatel_eog;
    int ma_rezerwacje;
    int cena;
    int numer;
    int plec;
    int stanowisko;
    int bagaz_dl;
    int bagaz_szer;
    int bagaz_wys;
};


struct StanMuzeum{
    int w_srodku;
    int max_w_srodku;
    int sprzedane_bilety;
    int zwrocone_bilety;
    int weszlo_razem;
};

inline void blad(const char* komunikat)
{
    perror(komunikat);
    exit(EXIT_FAILURE);
}


#endif
#ifndef DEFINICJE_H
#define DEFINICJE_H

#include <cstdio>
#include <cstdlib>
#include <cerrno>
#include <sys/types.h>

#define TYP_ZADANIE 1
#define TYP_KONIEC 2

struct Komunikat {
    long mtype;
    pid_t nadawca;
    int wiek;
    int obywatel_eog;
    int ma_rezerwacje;
    int cena;
};


struct StanMuzeum{
    int w_srodku;
    int max_w_srodku;
    int sprzedane_bilety;
};

inline void blad(const char* komunikat)
{
    perror(komunikat);
    exit(EXIT_FAILURE);
}


#endif
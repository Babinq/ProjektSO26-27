#include <cstdio>
#include <cstdlib>
#include <unistd.h>
#include "logger.h"
#include "ipc.h"
#include "definicje.h"

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        fprintf(stderr, "Uzycie: %s <numer>\n", argv[0]);
        return 1;
    }

    char nazwa[32];
    snprintf(nazwa,sizeof(nazwa),"zwiedzajacy %s",argv[1]);
    log_init(nazwa);

    srand(getpid());

    int msgid = kol_pobierz('K');

    Komunikat zad;
    zad.mtype = TYP_ZADANIE;
    zad.nadawca = getpid();
    zad.wiek = 1 + rand() % 100;
    zad.obywatel_eog = (rand() % 100) < 90;       
    zad.ma_rezerwacje = rand() % 2;               
    zad.cena = 0;

    log_zapis("wiek %d, idzie do kasy", zad.wiek);
    kol_wyslij(msgid, &zad);

    Komunikat odp;
    kol_odbierz(msgid, &odp, getpid());

    if (odp.cena < 0)
    {
        log_zapis("odmowa wstepu (brak rezerwacji darmowego biletu)");
        return 0;
    }
    log_zapis("kupil bilet, cena %d zl", odp.cena);
    
    int sem_limit = sem_pobierz('L');

    log_zapis("czeka na wesjcie");
    sem_P(sem_limit);
    log_zapis("Wszedl do muzeum");

    sleep(1 + rand() % 3);

    log_zapis("Wychodzi z muzemu");
    sem_V(sem_limit);

    return 0;
}
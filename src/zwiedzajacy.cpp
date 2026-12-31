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

    int sem_mutex = sem_pobierz('M');
    int shmid = shm_pobierz('S', sizeof(StanMuzeum));
    StanMuzeum *stan = (StanMuzeum *)shm_dolacz(shmid);

    Komunikat zad;
    zad.mtype = TYP_ZADANIE;
    zad.nadawca = getpid();
    zad.wiek = 1 + rand() % 100;
    zad.obywatel_eog = (rand() % 100) < 90;       
    zad.ma_rezerwacje = rand() % 2;               
    zad.cena = 0;
    zad.numer = atoi(argv[1]);
    zad.plec = rand() % 2;
    zad.stanowisko = -1;

    log_zapis("wiek %d, plec %c, idzie do kasy", zad.wiek, zad.plec == KOBIETA ? 'K' : 'M');
    kol_wyslij(msgid, &zad);

    Komunikat odp;
    kol_odbierz(msgid, &odp, getpid());

    if (odp.cena < 0)
    {
        log_zapis("odmowa wstepu (brak rezerwacji darmowego biletu)");
        shm_odlacz(stan);
        return 0;
    }
    log_zapis("kupil bilet, cena %d zl", odp.cena);

    int kol_kontrola = kol_pobierz('C');

    zad.mtype = TYP_ZGLOSZENIE;
    log_zapis("ustawia sie w kolejce do kontroli");
    kol_wyslij(kol_kontrola, &zad);

    Komunikat przydzial;
    kol_odbierz(kol_kontrola, &przydzial, getpid());
    log_zapis("kontrola na stanowisku %d", przydzial.stanowisko + 1);

    sleep(1 + rand() % 2);

    zad.mtype = TYP_PO_KONTROLI;
    zad.stanowisko = przydzial.stanowisko;
    kol_wyslij(kol_kontrola, &zad);

    int sem_limit = sem_pobierz('L');

    log_zapis("czeka na wejscie");
    sem_P(sem_limit);

    sem_P(sem_mutex);
    stan->w_srodku++;
    if (stan->w_srodku > stan->max_w_srodku)
        stan->max_w_srodku = stan->w_srodku;
    int teraz = stan->w_srodku;
    sem_V(sem_mutex);

    log_zapis("wszedl do muzeum (w srodku: %d)", teraz);

    sleep(1 + rand() % 3);

    sem_P(sem_mutex);
    stan->w_srodku--;
    int zostalo = stan->w_srodku;
    sem_V(sem_mutex);

    log_zapis("wychodzi z muzeum (w srodku: %d)", zostalo);
    sem_V(sem_limit);

    shm_odlacz(stan);

    return 0;
}
#include <cstdio>
#include <cstdlib>
#include "logger.h"
#include "definicje.h"
#include "ipc.h"

static int oblicz_cene(const Komunikat *k)
{
    bool uprawniony_do_darmowego =
        (k->wiek < 18) || (k->wiek < 26 && k->obywatel_eog);

    if (uprawniony_do_darmowego)
        return k->ma_rezerwacje ? 0 : -1;

    return k->obywatel_eog ? 22 : 32;
}

// Przyjmuje zwrot biletu od osoby z zbyt duzym bagzaem, 
// odeslanej z kontroli i oddaje pieniadze
// msgid - identyfikator kolejki komunikatow
// sem_mutex - semafor chroniacy liczniki w pamieci dzielonej
// stan - pamiec dzielona z licznikami biletow
// k - komunikat proszacy o zwrot od zwiedzajacego
static void przyjmij_zwrot(int msgid, int sem_mutex, StanMuzeum *stan, const Komunikat *k)
{
    sem_P(sem_mutex);
    stan->sprzedane_bilety--;
    stan->zwrocone_bilety++;
    sem_V(sem_mutex);

    Komunikat odp = *k;
    odp.mtype = k->nadawca;
    // kwote oblicza kasjer aby zwiedzajacy nie mogl podac wlasnej
    odp.cena = oblicz_cene(k);
    
    log_zapis("zwrot biletu: zwiedzajacy %d, oddano %d zl",k->numer,odp.cena);
    kol_wyslij(msgid, &odp);
}

int main()
{
    log_init("kasjer");

    int msgid = kol_pobierz('K');
    int sem_mutex = sem_pobierz('M');
    int shmid = shm_pobierz('S', sizeof(StanMuzeum));
    StanMuzeum *stan = (StanMuzeum *)shm_dolacz(shmid);

    log_zapis("rozpoczyna prace na kasie");

    Komunikat k;
    while (true)
    {
        kol_odbierz(msgid, &k, -TYP_KONIEC);
        if (k.mtype == TYP_KONIEC) break;

        if (k.mtype == TYP_ZWROT)
        {
            przyjmij_zwrot(msgid,sem_mutex, stan, &k);
            continue;
        }

        Komunikat odp;
        odp.mtype = k.nadawca;
        odp.nadawca = 0;
        odp.wiek = k.wiek;
        odp.obywatel_eog = k.obywatel_eog;
        odp.ma_rezerwacje = k.ma_rezerwacje;
        odp.cena = oblicz_cene(&k);

        if (odp.cena >= 0)
        {
            sem_P(sem_mutex);
            stan->sprzedane_bilety++;
            sem_V(sem_mutex);
        }

        log_zapis("zwiedzajacy PID %d, wiek %d: cena %d zl",
                  (int)k.nadawca, k.wiek, odp.cena);
        kol_wyslij(msgid, &odp);
    }

    log_zapis("konczy prace");
    shm_odlacz(stan);
    return 0;
}
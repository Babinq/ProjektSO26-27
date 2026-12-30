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
#include <cstdio>
#include <unistd.h>
#include "logger.h"
#include "definicje.h"
#include "ipc.h"

// Proces odpowiadajacy za kontrole kolejki oczekujacych na wejscie do muzeum,
// oraz stanowiska kontroli bezpieczenstwa przed wejsciem do muzeum.
// Proces korzysta z kolejki komunikatow do porozumiewania sie ze zwiedzajacymi

// Struktura osoby oczekujacej na wejscie do muzeum
struct Oczekujacy
{
    pid_t pid;
    int numer;
    int wiek;
    int plec;
    int przepuscil;
};

// Struktura stanowiska sprawdzajacego zwiedzajacych
struct Stanowisko
{
    int osoby;
    int dorosli;
    int plec;
};

// Zwykla tablica przechowujaca osoby oczekujace
static Oczekujacy kolejka[MAKS_ZWIEDZAJACYCH];
static int dlugosc = 0;
static Stanowisko stanowiska[LICZBA_STANOWISK];

// Do podanej plci przypisuje odpowiadajaca litere
// plec - plec klienta (KOBIETA - 0, MEZCZYZNA - 1)
// Zwraca pierwsza litere plci ('K' lub 'M')
static char litera(int plec)
{
    return plec == KOBIETA ? 'K' : 'M';
}

// Szuka wolnego stanowiska do ktorego moze podejsc zwiedzajacy
// o - osoba oczekujaca w kolejce
// Zwraca numer odpowiedniego stanowiska (0 lub 1), albo -1 gdy zadne nie pasuje
static int znajdz_stanowisko(const Oczekujacy *o)
{
    int puste = -1;
    for (int s = 0; s < LICZBA_STANOWISK; s++)
    {
        // Stanowisko nie moze byc pelne
        if (stanowiska[s].osoby >= MIEJSC_NA_STANOWISKU)
            continue;
        // Dzieci nie licza sie do reguly plci
        if (o->wiek < WIEK_DOROSLY) 
            return s;
        // Ta sama plec na stanowisku
        if (stanowiska[s].dorosli > 0 && stanowiska[s].plec == o->plec)
            return s;
        // Brak doroslych na stanowisku i nie znalezione wczesniej stanowisko
        if (stanowiska[s].dorosli == 0 && puste == -1)
            puste = s;
    }
    return puste;
}

// Sprawdza czy wymiary bagazu spelniaja normy (maks 55x35x20 cm)
// k - zgloszenie od zwiedzajacego z rozmiarami bagazu
// Zwraca true, gdy choc jeden z wymiarow jest za duzy
static bool bagaz_za_duzy(const Komunikat *k)
{
    return k->bagaz_dl > MAKS_BAGAZ_DL
        || k->bagaz_szer > MAKS_BAGAZ_SZER
        || k->bagaz_wys > MAKS_BAGAZ_WYS;
}

// Odmawia wejscie zwiedzajacemu z zbyt duzym bagazem
// i wysyla wiadomosc do zwiedzajacego ktory nastepnie udaje sie do kasy po zwrot
// msgid - identyfikator kolejki komunikatow
// k - zgloszenie zwiedzajacego, ktorego bagaz jest za duzy
static void odmow_wejscia(int msgid, const Komunikat *k)
{
    log_zapis("odmowa: zwiedzajacy %d bagaz %dx%dx%d",
        k->numer,k->bagaz_dl,k->bagaz_szer,k->bagaz_wys);
    
        Komunikat odp = {};
        odp.mtype = k->nadawca;
        // -1 oznacza odmowe
        odp.stanowisko = -1;
        kol_wyslij(msgid, &odp);
}

// Dodaje osobe do kolejki
// k - Komunikat o zgloszeniu do dodania do kolejki
static void dodaj_do_kolejki(const Komunikat *k)
{
    if (dlugosc >= MAKS_ZWIEDZAJACYCH)
    {
        log_zapis("BLAD: kolejka do kontroli jest pelna");
        return;
    }
    kolejka[dlugosc].pid = k->nadawca;
    kolejka[dlugosc].numer = k->numer;
    kolejka[dlugosc].wiek = k->wiek;
    kolejka[dlugosc].plec = k->plec;
    kolejka[dlugosc].przepuscil = 0;
    dlugosc++;
}

// Usuwa osobe z kolejki
// i - indeks usuwanej osoby
static void usun_z_kolejki(int i)
{
    for (int j = i; j < dlugosc - 1; j++)
        kolejka[j] = kolejka[j + 1];
    dlugosc--;
}

// Wpuszcza jedna osobe na kontrole
// msgid - kolejka komunikatow, przez ktora wysylamy przydzial
// Zwraca true, gdy kogos wpuszczono, false, gdy nikt nie moze wejsc
// Algorytm:
//  dla kazdej osoby w kolejce:
//      sprobuj znalezc odpowiadajace stanowisko
//      jesli pasuje do stanowiska:
//          zwieksz licznik przepuszczen wszystkim przed nia
//          usun ja z kolejki
//          dodaj do stanowiska sprawdzajacego i zwroc true
//      jesli przepuscila juz 5 osob:
//          zwroc false (nikt dodany do kolejki oczekujacej pozniej nie moze jej wyprzedzic)
//  zwroc false
static bool wpusc_kogos(int msgid)
{
    for (int i = 0; i < dlugosc; i++)
    {
        int s = znajdz_stanowisko(&kolejka[i]);
        if( s != -1)
        {
            for (int j = 0; j < i; j++)
                kolejka[j].przepuscil++;

            Oczekujacy o = kolejka[i];
            usun_z_kolejki(i);

            stanowiska[s].osoby++;
            if (o.wiek >= WIEK_DOROSLY)
            {
                stanowiska[s].dorosli++;
                stanowiska[s].plec = o.plec;
            }

            log_zapis("przydzial: zwiedzajacy %d plec %c wiek %d stanowisko %d osob %d przepuscil %d",
            o.numer, litera(o.plec), o.wiek, s + 1, stanowiska[s].osoby, o.przepuscil);
            
            Komunikat odp = {};
            odp.mtype = o.pid;
            odp.stanowisko = s;
            kol_wyslij(msgid, &odp);
            return true;
        }
        if (kolejka[i].przepuscil >= MAKS_PRZEPUSZCZEN)
            return false;
    }
    return false;
}

// Odejmuje osobe z podanego stanowiska
// k - Komunikat od zwiedzajacego ktory skonczyl kontrole 
//      (zawiera numer stanowiska, jego wiek i plec)
static void zwolnij_stanowisko(const Komunikat *k)
{
    int s = k->stanowisko;
    stanowiska[s].osoby--;
    if (k->wiek >= WIEK_DOROSLY)
        stanowiska[s].dorosli--;
    
    log_zapis("zwolnienie: zwiedzajacy %d plec %c wiek %d stanowisko %d osob %d",
    k->numer, litera(k->plec), k->wiek, s + 1, stanowiska[s].osoby);
}

int main()
{
    // zapis logow dolaczenie do kolejki komunikatow
    log_init("pracownik techniczny");
    int msgid = kol_pobierz('C');
    log_zapis("rozpoczyna prace na kontroli");

    Komunikat k;
    // Ciagle odbieranie komunikatow i na podstawie ich typow wywolywanie odpowiednich funkcji
    while (true)
    {
        // Proces spi tutaj, az przyjdzie wiadomosc (bez busy waiting).
        // ujemny typ = odiberz wiadomosc o najnizszym typie z zakresu 1-3,
        // czyli najpierw zgloszenia, potem zwolnienia, a na koncu "koniec"
        kol_odbierz(msgid, &k, -TYP_KONIEC_KONTROLI);
        if(k.mtype == TYP_KONIEC_KONTROLI) break;
        
        if (k.mtype == TYP_ZGLOSZENIE) 
        {
            if(bagaz_za_duzy(&k))
                odmow_wejscia(msgid,&k);
            else
                dodaj_do_kolejki(&k);
        }

        if (k.mtype == TYP_PO_KONTROLI) zwolnij_stanowisko(&k);
        
        // Jedna wiadomosc moze pozwolic wejsc kilku osobom,
        // wiec wpuszczamy, dopoki ktos pasuje do stanowiska
        while (wpusc_kogos(msgid));
    }

    // Koniec pracy
    log_zapis("konczy prace");
    return 0;
}
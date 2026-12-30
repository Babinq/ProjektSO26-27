#include <cstdio>
#include <cstdlib>
#include <unistd.h>
#include <sys/wait.h>
#include <csignal>
#include "definicje.h"
#include "ipc.h"



static volatile sig_atomic_t przerwano = 0;

static void obsluga_sigint(int)
{
    przerwano = 1;
}

static pid_t uruchom(const char* program, const char* arg)
{
    pid_t pid = fork();
    if (pid == -1)
    {
        blad("fork");
    }
    
    if(pid == 0)
    {
        execl(program,program,arg,(char *)NULL);
        blad("execl");
    }
    return pid;
}

int main(int argc, char *argv[])
{
    if (argc != 3)
    {
        fprintf(stderr, "Uzycie: %s <liczba_zwiedzajacych>\n",argv[0]);
        return 1;
    }
    int liczba = atoi(argv[1]);
    int N = atoi(argv[2]);
    if(liczba < 1 || liczba > 200 || N < 1 || N > 100)
    {
        fprintf(stderr, "Liczba zwiedzajacych musi byc w zakresie 1-200, N 1-100\n");
        return 1;
    }

    unlink("logs/raport_muzeum.log");

    struct sigaction sa;
    sa.sa_handler = obsluga_sigint;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;
    if (sigaction(SIGINT, &sa, NULL) == -1) 
        blad("sigaction");

    int sem_limit = sem_utworz('L', N);

    int sem_mutex = sem_utworz('M', 1);
    int shmid = shm_utworz('S', sizeof(StanMuzeum));

    StanMuzeum *stan = (StanMuzeum *)shm_dolacz(shmid);
    stan->w_srodku = 0;
    stan->max_w_srodku = 0;
    stan->sprzedane_bilety = 0;
    
    int msgid = kol_utworz('K');


    uruchom("./bin/dyrektor", "0");
    uruchom("./bin/kasjer", "0");
    uruchom("./bin/pracownik_tech", "0");

    pid_t zwiedzajacy[200];
    for (int i = 0; i < liczba; i++)
    {
        char numer[16];
        snprintf(numer, sizeof(numer), "%d", i + 1);
        zwiedzajacy[i] = uruchom("./bin/zwiedzajacy", numer);
    }

    for (int i = 0; i < liczba; i++)
    {
        if (przerwano) break;                 
        waitpid(zwiedzajacy[i], NULL, 0);     
    }

    Komunikat koniec;
    koniec.mtype = TYP_KONIEC;
    koniec.nadawca = getpid();
    koniec.wiek = koniec.obywatel_eog = koniec.ma_rezerwacje = koniec.cena = 0;
    kol_wyslij(msgid, &koniec);

    while (wait(NULL) > 0);

    printf("[main] max w muzeum: %d (limit N = %d), sprzedanych biletow: %d, w srodku na koncu: %d\n",
        stan->max_w_srodku, N, stan->sprzedane_bilety, stan->w_srodku);
    if (stan->max_w_srodku > N)
        printf("[main] BLAD: przekroczono limit N!\n");

    shm_odlacz(stan);
    shm_usun(shmid);
    sem_usun(sem_mutex);
    sem_usun(sem_limit);
    kol_usun(msgid);
    if (przerwano) printf("[main] przerwano (SIGINT), zasoby usuniete");

    printf("[main] koniec symulacji\n");
    return 0;

}
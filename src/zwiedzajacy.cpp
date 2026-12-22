#include <cstdio>
#include <cstdlib>
#include <unistd.h>
#include "logger.h"
#include "ipc.h"

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        fprintf(stderr, "Uzycie: %s <numer>",argv[0]);
        return 1;
    }
    
    char nazwa[32];
    snprintf(nazwa,sizeof(nazwa),"zwiedzajacy %s",argv[1]);
    log_init(nazwa);

    srand(getpid());

    int sem_limit = sem_pobierz('L');

    log_zapis("czeka na wesjcie");
    sem_P(sem_limit);
    log_zapis("Wszedl do muzeum");

    sleep(1 + rand() % 3);

    log_zapis("Wychodzi z muzemu");
    sem_V(sem_limit);

    return 0;
}
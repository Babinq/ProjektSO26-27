#include <cstdlib>
#include <cstdio>
#include <cerrno>
#include <sys/ipc.h>
#include <sys/sem.h>
#include "ipc.h"


union semun {
    int val;
    struct semid_ds *buf;
    unsigned short *array;
};

static key_t klucz(char id)
{
    key_t k = ftok(".", id);
    if (k == -1) {
        perror("ftok");
        exit(EXIT_FAILURE);
    }
    return k;
}

int sem_utworz(char id, int wartosc)
{
    int semid = semget(klucz(id), 1, IPC_CREAT | IPC_EXCL | 0600);
    if (semid == -1)
    {
        perror("semget (utworz)");
        exit(EXIT_FAILURE);
    }

    union semun arg;
    arg.val = wartosc;
    if(semctl(semid,0,SETVAL,arg) == -1)
    {
        perror("semctl SETVAL");
        exit(EXIT_FAILURE);
    }
    return semid;
}

int sem_pobierz(char id)
{
    int semid = semget(klucz(id),1,0);
    if (semid == -1)
    {
        perror("semget (pobierz)");
        exit(EXIT_FAILURE);
    }
    return semid;
}

static void zmien(int semid, int delta)
{
    struct sembuf op;
    op.sem_num = 0;
    op.sem_op = delta;
    op.sem_flg = SEM_UNDO;

    while (semop(semid, &op, 1) == -1)
    {
        if(errno != EINTR)
        {
            perror("semop");
            exit(EXIT_FAILURE);
        }
    }
}

void sem_P(int semid) { zmien(semid, -1); }
void sem_V(int semid) { zmien(semid, +1); }

void sem_usun(int semid)
{
    if(semctl(semid,0,IPC_RMID)==-1) perror("semctl IPC_RMID");
}

#include <cstdlib>
#include <cstdio>
#include <cerrno>
#include <sys/ipc.h>
#include <sys/sem.h>
#include <sys/msg.h>
#include <sys/shm.h>
#include "ipc.h"
#include "definicje.h"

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

int kol_utworz(char id)
{
    int msgid = msgget(klucz(id), IPC_CREAT | IPC_EXCL | 0600 );
    if (msgid == -1) 
    { 
        perror("msgget (utworz)"); 
        exit(EXIT_FAILURE);
    }
    return msgid;
}


int kol_pobierz(char id)
{
     int msgid = msgget(klucz(id), 0);
    if (msgid == -1) 
    { 
        perror("msgget (pobierz)"); 
        exit(EXIT_FAILURE);
    }
    return msgid;
}


void kol_wyslij(int msgid, const Komunikat *k)
{
    while(msgsnd(msgid, k, sizeof(Komunikat)- sizeof(long),0) == -1)
    {
        if(errno != EINTR) 
        {
            perror("msgsnd");
            exit(EXIT_FAILURE);
        }
    }
}


void kol_odbierz(int msgid, Komunikat *k, long typ)
{
     while(msgrcv(msgid, k, sizeof(Komunikat)- sizeof(long), typ, 0) == -1)
    {
        if(errno != EINTR) 
        {
            perror("msgrcv");
            exit(EXIT_FAILURE);
        }
    }
}


void kol_usun(int msgid)
{
    if (msgctl(msgid, IPC_RMID, NULL) == -1)
        perror("msgctl IPC_RMID");
}


int shm_utworz(char id, size_t rozmiar)
{
    int shmid = shmget(klucz(id), rozmiar, IPC_CREAT | IPC_EXCL | 0600);
    if (shmid == -1)
    {
        perror("shmget (utworz)");
        exit(EXIT_FAILURE);
    }
    return shmid;
}

int shm_pobierz(char id, size_t rozmiar)
{
    int shmid = shmget(klucz(id), rozmiar, 0);
    if (shmid == -1)
    {
        perror("shmget (pobierz)");
        exit(EXIT_FAILURE);
    }
    return shmid;
}

void *shm_dolacz(int shmid)
{
    void *adres = shmat(shmid,NULL,0);
    if (adres == (void*)-1)
    {
        perror("shmat");
        exit(EXIT_FAILURE);
    }
    return adres;
}

void shm_odlacz(void *adres)
{
    if (shmdt(adres) == -1) perror("shmdt");
}

void shm_usun(int shmid)
{
    if (shmctl(shmid, IPC_RMID, NULL) == -1) perror("shmctl IPC_RMID");
}
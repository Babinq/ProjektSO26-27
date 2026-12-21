#ifndef IPC_H
#define IPC_H

#include <sys/types.h>

int sem_utworz(char id, int wartosc);

int sem_pobierz(char id);

void sem_P(int semid);
void sem_V(int semid);

void sem_usun(int semid);


#endif
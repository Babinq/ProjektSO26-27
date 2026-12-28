#ifndef IPC_H
#define IPC_H

#include <sys/types.h>
#include "definicje.h"

#pragma region obsluga semaforow
int sem_utworz(char id, int wartosc);

int sem_pobierz(char id);

void sem_P(int semid);
void sem_V(int semid);

void sem_usun(int semid);
#pragma endregion

#pragma region obsluga kolejki komunikatow
int kol_utworz(char id);
int kol_pobierz(char id);

void kol_wyslij(int msgid, const Komunikat *k);
void kol_odbierz(int msgid, Komunikat *k, long typ);

void kol_usun(int msgid);
#pragma endregion

#endif
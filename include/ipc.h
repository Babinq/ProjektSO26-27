#ifndef IPC_H
#define IPC_H

#include <sys/types.h>
#include <cstddef>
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

int shm_utworz(char id, size_t rozmiar);
int shm_pobierz(char id, size_t rozmiar);
void *shm_dolacz(int shmid);
void shm_odlacz(void *adres);
void shm_usun(int shmid);

#endif
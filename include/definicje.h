#ifndef DEFINICJE_H
#define DEFINICJE_H

#include <cstdio>
#include <cstdlib>
#include <cerrno>

inline void blad(const char* komunikat)
{
    perror(komunikat);
    exit(EXIT_FAILURE);
}


#endif
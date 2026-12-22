#include <cstdio>
#include <unistd.h>
#include "logger.h"

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        fprintf(stderr, "Uzycie: %s <numer>",argv[0]);
        return 1;
    }

    log_init("pracownik techniczny");
    log_zapis("rozpoczyna prace w muzeum");
    return 0;
}
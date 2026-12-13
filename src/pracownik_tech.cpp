#include <cstdio>
#include <unistd.h>

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        fprintf(stderr, "Uzycie: %s <numer>",argv[0]);
        return 1;
    }
    printf("[pracownik techniczny %s] PID=%d rozpoczyna prace\n",argv[1],getpid());
    return 0;
}
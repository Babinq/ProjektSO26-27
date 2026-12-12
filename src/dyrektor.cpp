#include <cstdio>
#include <unistd.h>

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        fprintf(stderr, "Uzycie: %s <numer>",argv[0]);
        return 1;
    }
    printf("[dyrektor %s] PID=%d otwiera muzeum\n",argv[1],getpid());
    return 0;
}
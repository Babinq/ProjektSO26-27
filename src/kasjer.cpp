#include <cstdio>
#include <unistd.h>

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        fprintf(stderr, "Uzycie: %s <numer>",argv[0]);
        return 1;
    }
    printf("[kasjer %s] PID=%d rozpoczal prace na kasie\n",argv[1],getpid());
    return 0;
}
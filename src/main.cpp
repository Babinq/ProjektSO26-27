#include <cstdio>
#include <cstdlib>
#include <unistd.h>
#include <sys/wait.h>

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        fprintf(stderr, "Uzycie: %s <liczba_zwiedzajacych>\n",argv[0]);
        return 1;
    }
    int liczba = atoi(argv[1]);
    if(liczba < 1 || liczba > 200)
    {
        fprintf(stderr, "Liczba zwiedzajacych musi byc w zakresie 1-200\n");
        return 1;
    }


    pid_t pid = fork();
    if (pid == -1)
    {
        printf("blad fork\n");
        exit(1);
    }
    
    if(pid == 0)
    {
        execl("./bin/dyrektor","./bin/dyrektor","0",(char *)NULL);
    }

    while(wait(NULL) > 0);
    printf("[main] koniec symulacji\n");
    return 0;

}
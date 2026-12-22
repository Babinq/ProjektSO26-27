#include <cstdio>
#include <cstdlib>
#include <unistd.h>
#include <sys/wait.h>
#include "definicje.h"
#include "ipc.h"


static pid_t uruchom(const char* program, const char* arg)
{
    pid_t pid = fork();
    if (pid == -1)
    {
        blad("fork");
    }
    
    if(pid == 0)
    {
        execl(program,program,arg,(char *)NULL);
        blad("execl");
    }
    return pid;
}

int main(int argc, char *argv[])
{
    if (argc != 3)
    {
        fprintf(stderr, "Uzycie: %s <liczba_zwiedzajacych>\n",argv[0]);
        return 1;
    }
    int liczba = atoi(argv[1]);
    int N = atoi(argv[2]);
    if(liczba < 1 || liczba > 200 || N < 1 || N > 100)
    {
        fprintf(stderr, "Liczba zwiedzajacych musi byc w zakresie 1-200, N 1-100\n");
        return 1;
    }

    unlink("logs/raport_muzeum.log");
    int sem_limit = sem_utworz('L', N);

    uruchom("./bin/dyrektor","0");
    uruchom("./bin/kasjer","0");
    uruchom("./bin/pracownik_tech","0");
    
    for (int i=1; i<=liczba; i++)
    {
        char numer[10];
        snprintf(numer,sizeof(numer),"%d",i);
        uruchom("./bin/zwiedzajacy",numer);
    }
   
    while(wait(NULL) > 0);

    sem_usun(sem_limit);
    printf("[main] koniec symulacji\n");
    return 0;

}
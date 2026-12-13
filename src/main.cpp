#include <cstdio>
#include <cstdlib>
#include <unistd.h>
#include <sys/wait.h>
#include "definicje.h"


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

    uruchom("./bin/dyrektor","0");
    uruchom("./bin/kasjer","0");
    uruchom("./bin/pracownik_tech","0");
    
    for (int i=1; i<=20; i++)
    {
        char numer[10];
        snprintf(numer,sizeof(numer),"%d",i);
        uruchom("./bin/zwiedzajacy",numer);
    }
   
    while(wait(NULL) > 0);
    printf("[main] koniec symulacji\n");
    return 0;

}
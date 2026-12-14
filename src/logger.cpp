#include <cstdio>
#include <cstdarg>
#include <ctime>
#include <cstring>
#include <fcntl.h>
#include <unistd.h>
#include "logger.h"

static const char* PLIK_LOGU = "logs/raport_muzeum.log";
static char nazwa_procesu[64] = "?";

void log_init(const char *nazwa)
{
    snprintf(nazwa_procesu,sizeof(nazwa_procesu),"%s",nazwa);
}

void log_zapis(const char *format, ...)
{
    char tresc[256];
    va_list args;
    va_start(args,format);
    vsnprintf(tresc, sizeof(tresc), format, args);
    va_end(args);

    char czas[16];
    time_t teraz = time(NULL);
    struct tm tm_info;
    localtime_r(&teraz,&tm_info);
    strftime(czas,sizeof(czas),"%H:%M:%S",&tm_info);

    char linia[400];
    int dl = snprintf(linia,sizeof(linia),"%s [%s, PID %d] %s\n",
                        czas,nazwa_procesu,getpid(),tresc);

    if (dl < 0) return;
    if (dl > (int)sizeof(linia) - 1) dl = sizeof(linia) - 1;

    int fd = open(PLIK_LOGU, O_WRONLY | O_CREAT | O_APPEND, 0600);
    if (fd == -1) {perror("open logu"); return;}
    if (write(fd,linia,dl)== -1) perror("write logu");
    if (close(fd) == -1) perror("close logu");

    write(STDOUT_FILENO,linia,dl);
    
}
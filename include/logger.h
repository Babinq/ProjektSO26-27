#ifndef LOGGER_H
#define LOGGER_H

void log_init(const char *nazwa);

void log_zapis(const char *format, ...);

#endif
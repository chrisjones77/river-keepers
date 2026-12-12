#ifndef STDIO_H
#define STDIO_H
typedef struct iocb FILE;
extern FILE *stdin,*stdout,*stderr;
extern FILE *fopen();
#define EOF -1
#define NULL 0
#endif

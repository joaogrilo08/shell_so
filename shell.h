#ifndef SHELL_H
#define SHELL_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/wait.h>  // Para wait()
#include <fcntl.h>
#include <errno.h>
#include <pthread.h>
#include <ctype.h>
#include <time.h>

/* Constantes */
#define BG 1
#define FG 0
#define MAX_COPIAS 100

/* Tipos de dados personalizados */
typedef struct {
    char msg[100];
    int tempo;
} aviso_t;

typedef struct {
    char fonte[100];
    char destino[100];
    int buffsize;
} copiar_t;

/* Variáveis globais */
extern char historico[MAX_COPIAS][130];
extern int indice_copias;

/* Protótipos das funções */
int parse(char *buf, char **args);
void execute(int numargs, char **args);
int builtin(char **args);
int fd_is_valid(int fd);
void openfile(char * nome);
void closefd(int fd);
void readfile(char *fd_str, char *nbytes_str);
void fileinfo(void);
void displayBitOps(unsigned short um, unsigned short dois);
void maior(char *file1, char *file2);
void setx(char *file);
void removerl(char *file);
void sols(char *dir);


// Comandos socp
void ioCopy(int IN, int OUT);
void socp(const char *source, const char *dest);
void socp_with_blocksize(const char *source, const char *dest, size_t blocksize);
int ultimo(int *numargs, char **args);

// Comandos internos
void calc(char *value1, char *op, char *value2);
void bits(char *op1, char *op, char *op2);
int isjpg(int fileDescriptor);
void check_jpeg(const char *filename);

// Redirecionamentos
int redirects(int numargs, char *args[]);

// Threads & wrappers
void aviso(char *mesg, int tempo);
void *avisowrapper(void *args);        // seguro
void *avisowrapperMAU(void *args);     // inseguro
void *socpwrapper(void *args);
void listar_copias();                  // comando lnfoCopias

#endif

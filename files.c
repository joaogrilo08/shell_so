#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>
#include <sys/resource.h>
#include "shell.h"

int fd_is_valid(int fd) {
    return fcntl(fd, F_GETFD) != -1 || errno != EBADF;
}

void openfile(char *nome) {
    int fd = open(nome, O_RDONLY);
    if (fd >= 0)
        printf("Aberto %s para operaçoes de leitura com descritor fd %d\n", nome, fd);
    else
        perror(nome);
}

void closefd(int fd) {
    if (close(fd) < 0)
        printf("closefd %d falhou\n", fd);
    else
        printf("%d fechado com sucesso\n", fd);
}

void readfile(char *fd_str, char *nbytes_str) {
    int fd = atoi(fd_str);
    int nbytes = atoi(nbytes_str);
    if (!fd_is_valid(fd)) {
        printf("FD inválido\n");
        return;
    }
    char buffer[nbytes];
    int n = read(fd, buffer, nbytes);
    if (n < 0) {
        perror("Erro ao ler");
        return;
    }
    printf("ASCII: ");
    for (int i = 0; i < n; i++)
        putchar(buffer[i]);
    printf("\nHEX  : ");
    for (int i = 0; i < n; i++)
        printf("%02X ", (unsigned char)buffer[i]);
    printf("\n");
}

void fileinfo() {
    FILE *fp = stdout;
    int fd_stdout = fileno(fp);
    if (fp == NULL)
        printf("STDOUT está fechado\n");
    else
        printf("STDOUT está aberto : descritor %d\n", fd_stdout);

    struct rlimit lim;
    getrlimit(RLIMIT_NOFILE, &lim);
    printf("Processo pode ter até %lu ficheiros abertos\n", lim.rlim_cur);

    int count = 0;
    printf("Descritores abertos: ");
    for (int i = 0; i < (int)lim.rlim_cur; i++) {
        if (fd_is_valid(i)) {
            printf("%d ", i);
            count++;
        }
    }
    printf("\nTotal de descritores abertos: %d\n", count);
}

// ----- displayBitOps -----

typedef unsigned short tipo;

void printBits(tipo numero, tipo mascara) {
    while (mascara > 0) {
        if ((numero & mascara) == 0)
            putchar('0');
        else
            putchar('1');
        mascara >>= 1;
    }
}

void printBitsLn(tipo numero, tipo mascara) {
    printBits(numero, mascara);
    putchar('\n');
}

void displayBitOps(tipo um, tipo dois) {
    tipo mask = 0x8000;

    printf("um:        bin: "); printBitsLn(um, mask);
    printf("           dec: %hu\n", um);
    printf("           oct: %o\n", um);
    printf("           hex: %X\n", um);

    printf("dois:      bin: "); printBitsLn(dois, mask);
    printf("           dec: %hu\n", dois);
    printf("           oct: %o\n", dois);
    printf("           hex: %X\n", dois);

    printf("um & dois: bin: "); printBitsLn(um & dois, mask);
    printf("um | dois: bin: "); printBitsLn(um | dois, mask);
    printf("um ^ dois: bin: "); printBitsLn(um ^ dois, mask);
    printf("um &~dois: bin: "); printBitsLn(um & (~dois), mask);
}

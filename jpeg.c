// jpeg.c
#include "shell.h"
#include <fcntl.h>
#include <unistd.h>

int isjpg(int fileDescriptor)
{
    unsigned char b[4];
    int n;
    
    /* Ler os primeiros 4 bytes do arquivo */
    n = read(fileDescriptor, b, 4);
    
    /* Verificar se leu 4 bytes */
    if (n != 4) {
        return 0;
    }
    
    /* Voltar ao início do arquivo */
    if (lseek(fileDescriptor, 0, SEEK_SET) == -1) {
        return 0;
    }
    
    /* Verificar os magic bytes para diferentes tipos de JPEG */
    if (b[0] == 0xFF && b[1] == 0xD8 && b[2] == 0xFF) {
        switch (b[3]) {
            case 0xE0: /* Standard JPEG/JFIF */
            case 0xE1: /* JPEG with Exif */
            case 0xE2: /* Canon CIFF */
            case 0xE8: /* SPIFF */
                return 1;
        }
    }
    
    return 0;
}

void check_jpeg(const char *filename)
{
    int fd;
    
    /* Abrir o arquivo */
    fd = open(filename, O_RDONLY);
    if (fd == -1) {
        perror(filename);
        return;
    }
    
    /* Verificar se é JPEG */
    if (isjpg(fd)) {
        printf("'%s' é um arquivo JPEG válido\n", filename);
        /* Opcional: mostrar os primeiros bytes em hexadecimal */
        unsigned char b[4];
        lseek(fd, 0, SEEK_SET);
        read(fd, b, 4);
        printf("Magic bytes: %02X-%02X-%02X-%02X\n", b[0], b[1], b[2], b[3]);
    } else {
        printf("'%s' NÃO é um arquivo JPEG\n", filename);
    }
    
    /* Fechar o arquivo */
    close(fd);
}
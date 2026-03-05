#include "shell.h"

#define FILE_MODE 0644

// Função auxiliar fornecida
int dupandclose(int fd, int fdold, int numargs, char *args[]) {
    if (fd < 0 || fdold < 0) {
        perror("Invalid fds");
        exit(1);
    }
    dup2(fd, fdold);
    close(fd);
    args[numargs-2] = NULL;
    return (numargs-2);
}

// Função principal de redirecionamento
int redirects(int numargs, char *args[]) {
    // Passo 1: Tratar do redirect do 2> (stderr)
    if (numargs >= 3 && strcmp(args[numargs-2], "2>") == 0) {
        int fd = creat(args[numargs-1], FILE_MODE);
        if (fd == -1) {
            perror("Error creating error output file");
            return -1;
        }
        numargs = dupandclose(fd, STDERR_FILENO, numargs, args);
    }

    // Passo 2: Tratar do redirect do > (stdout) e >> (append)
    if (numargs >= 3) {
        if (strcmp(args[numargs-2], ">") == 0) {
            // Criar novo arquivo ou sobrescrever existente
            int fd = creat(args[numargs-1], FILE_MODE);
            if (fd == -1) {
                perror("Error creating output file");
                return -1;
            }
            numargs = dupandclose(fd, STDOUT_FILENO, numargs, args);
        }
        else if (strcmp(args[numargs-2], ">>") == 0) {
            // Abrir arquivo para append
            int fd = open(args[numargs-1], O_WRONLY | O_CREAT | O_APPEND, FILE_MODE);
            if (fd == -1) {
                perror("Error opening file for append");
                return -1;
            }
            numargs = dupandclose(fd, STDOUT_FILENO, numargs, args);
        }
    }

    // Passo 3: Tratar do redirect < (stdin)
    if (numargs >= 3 && strcmp(args[numargs-2], "<") == 0) {
        int fd = open(args[numargs-1], O_RDONLY);
        if (fd == -1) {
            perror("Error opening input file");
            return -1;
        }
        numargs = dupandclose(fd, STDIN_FILENO, numargs, args);
    }

    return numargs;
}
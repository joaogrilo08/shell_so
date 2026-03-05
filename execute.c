#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <sys/wait.h>
#include "shell.h"

// Verifica se o último argumento é '&' e atualiza o modo de execução
int ultimo(int *numargs, char **args) {
    if (*numargs == 0)
        return -1;
    if (strcmp(args[*numargs - 1], "&") == 0) {
        (*numargs)--;
        args[*numargs] = NULL;
        return BG;
    }
    return FG;
}

// Verifica se há um pipe '|' entre os argumentos
int containsPipe(int numArgs, char **args) {
    for (int i = 0; i < numArgs; i++) {
        if (strcmp(args[i], "|") == 0)
            return i;
    }
    return -1;
}

// Executa um comando (com ou sem pipe ou background)
void execute(int numargs, char **args) {
    int pid, status;
    int isBackground = 0;

    // Verifica se o último argumento é "&"
    if (numargs > 0 && strcmp(args[numargs - 1], "&") == 0) {
        isBackground = 1;
        args[--numargs] = NULL;
    }

    // Verifica se há um pipe
    int pipeIndex = containsPipe(numargs, args);
    if (pipeIndex > 0) {
        int pipefd[2];
        args[pipeIndex] = NULL; // separa os dois comandos

        if (pipe(pipefd) == -1) {
            perror("pipe");
            exit(EXIT_FAILURE);
        }

        if ((pid = fork()) < 0) {
            perror("fork");
            exit(EXIT_FAILURE);
        }

        if (pid == 0) { // Primeiro processo (escreve no pipe)
            dup2(pipefd[1], STDOUT_FILENO);
            close(pipefd[0]);
            close(pipefd[1]);

            if (redirects(pipeIndex, args) == -1) {
                fprintf(stderr, "Erro no redirecionamento (comando 1)\n");
                exit(EXIT_FAILURE);
            }

            execvp(args[0], args);
            perror("execvp (cmd 1)");
            exit(EXIT_FAILURE);
        }

        // Segundo processo (lê do pipe)
        char **secondCmd = &args[pipeIndex + 1];
        int secondArgs = numargs - pipeIndex - 1;

        int pid2 = fork();
        if (pid2 < 0) {
            perror("fork");
            exit(EXIT_FAILURE);
        }

        if (pid2 == 0) {
            dup2(pipefd[0], STDIN_FILENO);
            close(pipefd[0]);
            close(pipefd[1]);

            if (redirects(secondArgs, secondCmd) == -1) {
                fprintf(stderr, "Erro no redirecionamento (comando 2)\n");
                exit(EXIT_FAILURE);
            }

            execvp(secondCmd[0], secondCmd);
            perror("execvp (cmd 2)");
            exit(EXIT_FAILURE);
        }

        close(pipefd[0]);
        close(pipefd[1]);

        if (!isBackground) {
            waitpid(pid, &status, 0);
            waitpid(pid2, &status, 0);
        } else {
            printf("[Background PIDs: %d, %d]\n", pid, pid2);
        }

        return;
    }

    // Execução normal (sem pipe)
    if ((pid = fork()) < 0) {
        perror("fork");
        exit(EXIT_FAILURE);
    }

    if (pid == 0) {
        if (isBackground) {
            int nullout = open("/dev/null", O_WRONLY);
            if (nullout != -1) {
                dup2(nullout, STDOUT_FILENO);
                dup2(nullout, STDERR_FILENO);
                close(nullout);
            }
        }

        if (redirects(numargs, args) == -1) {
            fprintf(stderr, "Erro no redirecionamento\n");
            exit(EXIT_FAILURE);
        }

        execvp(args[0], args);
        perror("execvp");
        exit(EXIT_FAILURE);
    }

    if (!isBackground) {
        waitpid(pid, &status, 0);
    } else {
        printf("[Background PID: %d]\n", pid);
    }
}

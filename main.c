#include "shell.h"
#include <unistd.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include "threads.h"
#include "recursos.h"




char prompt[100];

int main() {
    
    int len, numargs;
    char linha[1024];
    char *args[64];
    init_tempo_shell();

    strcpy(prompt, "SOSHELL:prompt>");

    while (1) {
        if (isatty(STDIN_FILENO)) {
            printf("%s", prompt);
            fflush(stdout);
        }

        if (fgets(linha, sizeof(linha) - 1, stdin) == NULL) {
            if (feof(stdin)) break;
            perror("Erro na leitura");
            exit(1);
        }

        len = strlen(linha);
        if (len == 0 || (len == 1 && linha[0] == '\n')) continue;

        if (linha[len - 1] == '\n') {
            linha[len - 1] = '\0';
        }

        numargs = parse(linha, args);

        if (!builtin(args)) {
            execute(numargs, args);
        }
    }
}

int builtin(char **args) {
    if (args[0] == NULL) return 0;

    // Comando sair
    if (strcmp(args[0], "sair") == 0) {
        exit(0);
    }

    // Prompt personalizado
    if (strlen(args[0]) > 4 && strncmp(args[0], "PS1=", 4) == 0) {
        strcpy(prompt, args[0] + 4);
        return 1;
    }

    // obterinfo
    if (strcmp(args[0], "obterinfo") == 0) {
        printf("SO Shell 2025 - versão 1.0\n");
        return 1;
    }

    // quemsoueu
    if (strcmp(args[0], "quemsoueu") == 0) {
        system("id");
        return 1;
    }

    // easter egg
    if (strncmp(args[0], "42", 2) == 0) {
        printf("42 é a resposta para tudo.\n");
        printf("https://pt.wikipedia.org/wiki/The_Hitchhiker's_Guide_to_the_Galaxy\n");
        return 1;
    }

    // Threads: aviso mau
    if (strcmp(args[0], "avisomau") == 0) {
        pthread_t th;
        pthread_create(&th, NULL, avisowrapperMAU, (void *)args);
        pthread_detach(th);
        return 1;
    }

    // Threads: aviso correto
    if (strcmp(args[0], "aviso") == 0) {
        if (args[1] == NULL || args[2] == NULL) {
            fprintf(stderr, "Uso: aviso <mensagem> <tempo>\n");
            return 1;
        }

        aviso_t *ptr = malloc(sizeof(aviso_t));
        strcpy(ptr->msg, args[1]);
        ptr->tempo = atoi(args[2]);

        pthread_t th;
        pthread_create(&th, NULL, avisowrapper, (void *)ptr);
        pthread_detach(th);
        return 1;
    }

    // Threads: aviso bloqueante
    if (strcmp(args[0], "avisoTeste") == 0) {
        if (args[1] == NULL || args[2] == NULL) {
            fprintf(stderr, "Uso: avisoTeste <mensagem> <tempo>\n");
            return 1;
        }

        aviso(args[1], atoi(args[2]));
        return 1;
    }

    // Threads: cópia assíncrona socpthread
    if (strcmp(args[0], "socpthread") == 0) {
        if (!args[1] || !args[2]) {
            fprintf(stderr, "Uso: socpthread origem destino [blksize]\n");
            return 1;
        }

        copiar_t *ptr = malloc(sizeof(copiar_t));
        strcpy(ptr->fonte, args[1]);
        strcpy(ptr->destino, args[2]);
        ptr->buffsize = args[3] ? atoi(args[3]) : 4096;

        pthread_t th;
        pthread_create(&th, NULL, socpwrapper, (void *)ptr);
        pthread_detach(th);
        return 1;
    }

    // Histórico de cópias
    if (strcmp(args[0], "lnfoCopias") == 0) {
        listar_copias();
        return 1;
    }

    // Comando cd (com suporte a cd -)
    static char previous_dir[1024] = "";

    if (strcmp(args[0], "cd") == 0) {
        int err;
        char current_dir[1024];

        if (getcwd(current_dir, sizeof(current_dir)) == NULL) {
            perror("getcwd");
            return 1;
        }

        if (args[1] != NULL && strcmp(args[1], "-") == 0) {
            if (previous_dir[0] == '\0') {
                fprintf(stderr, "cd: diretório anterior não definido\n");
                return 1;
            }
            err = chdir(previous_dir);
            if (err == 0) {
                strcpy(previous_dir, current_dir);
                printf("%s\n", getcwd(current_dir, sizeof(current_dir)));
            }
        } else if (args[1] == NULL || strcmp(args[1], "~") == 0 || strcmp(args[1], "$HOME") == 0) {
            strcpy(previous_dir, current_dir);
            err = chdir(getenv("HOME"));
        } else if (strcmp(args[1], "..") == 0) {
            strcpy(previous_dir, current_dir);
            err = chdir("..");
        } else {
            strcpy(previous_dir, current_dir);
            err = chdir(args[1]);
        }

        if (err < 0) {
            perror(args[1]);
        }
        return 1;
    }

    // socp (com ou sem blocksize)
    if (strcmp(args[0], "socp") == 0) {
        if (args[1] && args[2]) {
            if (args[3]) socp_with_blocksize(args[1], args[2], atoi(args[3]));
            else socp(args[1], args[2]);
        } else {
            printf("Erro de sintaxe\nUso: socp origem destino [blocksize]\n");
        }
        return 1;
    }

    // calc
    if (strcmp(args[0], "calc") == 0 && args[1] && args[2] && args[3] && args[4] == NULL) {
        calc(args[1], args[2], args[3]);
        return 1;
    }

    // bits
    if (strcmp(args[0], "bits") == 0) {
        if (args[1] && args[2] && strcmp(args[2], "~") == 0 && args[3] == NULL) {
            bits(args[1], "~", NULL);
            return 1;
        }
        if (args[1] && args[2] && args[3] && args[4] == NULL) {
            bits(args[1], args[2], args[3]);
            return 1;
        }
        printf("Uso incorreto: bits op1 operador op2  ou bits op ~\n");
        return 1;
    }

    // isjpeg
    if (strcmp(args[0], "isjpeg") == 0) {
        if (args[1] == NULL) {
            printf("Uso: isjpeg nome.jpg\n");
            return 1;
        }
        check_jpeg(args[1]);
        return 1;
    }

    // Ficha P6: openfile
    if (strcmp(args[0], "openfile") == 0) {
        if (args[1]) openfile(args[1]);
        else printf("Uso: openfile <nome>\n");
        return 1;
    }

    if (strcmp(args[0], "closefd") == 0) {
        if (args[1]) closefd(atoi(args[1]));
        else printf("Uso: closefd <fd>\n");
        return 1;
    }

    if (strcmp(args[0], "fd_is_valid") == 0) {
        if (args[1]) {
            int fd = atoi(args[1]);
            printf("FD %d é %s válido\n", fd, fd_is_valid(fd) ? "" : "não");
        } else {
            printf("Uso: fd_is_valid <fd>\n");
        }
        return 1;
    }

    if (strcmp(args[0], "read") == 0) {
        if (args[1] && args[2]) {
            readfile(args[1], args[2]);
        } else {
            printf("Uso: read <fd> <nbytes>\n");
        }
        return 1;
    }

    if (strcmp(args[0], "fileinfo") == 0) {
        fileinfo();
        return 1;
    }

    if (strcmp(args[0], "displayBitOps") == 0) {
        if (args[1] && args[2]) {
            displayBitOps((unsigned short)atoi(args[1]), (unsigned short)atoi(args[2]));
        } else {
            printf("Uso: displayBitOps <um> <dois>\n");
        }
        return 1;
    }
    if (strcmp(args[0], "maior") == 0 && args[1] && args[2]) {
    maior(args[1], args[2]);
    return 1;
}

if (strcmp(args[0], "setx") == 0 && args[1]) {
    setx(args[1]);
    return 1;
}

if (strcmp(args[0], "removerl") == 0 && args[1]) {
    removerl(args[1]);
    return 1;
}

if (strcmp(args[0], "sols") == 0) {
    sols(args[1]);
    return 1;
}

if (strcmp(args[0], "recursos") == 0) {
    mostrar_recursos();
    return 1;
}

    return 0;
}

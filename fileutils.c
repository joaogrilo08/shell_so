#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>
#include <dirent.h>
#include <time.h>
#include "shell.h"

// Comando: maior <ficheiro1> <ficheiro2>
void maior(char *file1, char *file2)
{
    struct stat s1, s2;

    if (stat(file1, &s1) < 0)
    {
        perror(file1);
        return;
    }
    if (stat(file2, &s2) < 0)
    {
        perror(file2);
        return;
    }

    if (s1.st_size >= s2.st_size)
        printf("Maior: %s (%.2f KB)\n", file1, s1.st_size / 1024.0);
    else
        printf("Maior: %s (%.2f KB)\n", file2, s2.st_size / 1024.0);
}

// Comando: setx <ficheiro> (adiciona permissão de execução ao dono)
void setx(char *file)
{
    struct stat st;
    if (stat(file, &st) < 0)
    {
        perror(file);
        return;
    }

    mode_t novoModo = st.st_mode | S_IXUSR;
    if (chmod(file, novoModo) < 0)
    {
        perror("chmod");
    }
    else
    {
        printf("Permissão de execução atribuída ao dono em %s\n", file);
    }
}

// Comando: removerl <ficheiro> (remove leitura do grupo e outros)
void removerl(char *file)
{
    struct stat st;
    if (stat(file, &st) < 0)
    {
        perror(file);
        return;
    }

    mode_t novoModo = st.st_mode & ~(S_IRGRP | S_IROTH);
    if (chmod(file, novoModo) < 0)
    {
        perror("chmod");
    }
    else
    {
        printf("Permissões de leitura removidas (grupo e outros) de %s\n", file);
    }
}

// Comando: sols [diretório] (lista ficheiros no diretório)
void sols(char *dir)
{
    DIR *d;
    struct dirent *entry;
    struct stat info;
    char path[1024];

    if (dir == NULL)
        dir = ".";

    d = opendir(dir);
    if (!d)
    {
        perror("opendir");
        return;
    }

    // Cabeçalho
      printf("\n%-25s %-12s %-16s %s\n", "Nome do Ficheiro", "Inode", "Tamanho (bytes)", "Última Modificação");
    printf("%-25s %-12s %-16s %s\n", "-------------------------", "------------", "----------------", "--------------------------");


    while ((entry = readdir(d)) != NULL)
    {
        snprintf(path, sizeof(path), "%s/%s", dir, entry->d_name);

        if (stat(path, &info) == 0)
        {
            
            {
                char *mod = ctime(&info.st_mtime);
                if (mod[strlen(mod) - 1] == '\n')
                    mod[strlen(mod) - 1] = '\0';
                printf("%-25s %-12ld %-16ld %s\n",
                       entry->d_name,
                       (long)info.st_ino,
                       (long)info.st_size,
                       mod);
            }
        }
    }

    closedir(d);
}

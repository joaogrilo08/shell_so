#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include "shell.h"

// Buffer circular para histórico das cópias
char historico[MAX_COPIAS][130];
int indice_copias = 0;

// Função original de espera + aviso
void aviso(char *mesg, int tempo) {
    while (tempo > 0) {
        sleep(1);
        tempo--;
    }
    fprintf(stderr, "Aviso : %s\n", mesg);
}

// Wrapper inseguro (versão MAU)
void *avisowrapperMAU(void *args) {
    char **pargs = (char **)args;
    aviso(pargs[1], atoi(pargs[2]));
    return NULL;
}

// Wrapper seguro para aviso
void *avisowrapper(void *args) {
    aviso_t *ptr = (aviso_t *)args;
    aviso(ptr->msg, ptr->tempo);
    free(ptr);
    return NULL;
}

// Wrapper da cópia socpthread
void *socpwrapper(void *args) {
    copiar_t *ptr = (copiar_t *) args;

    // Executar cópia
    socp_with_blocksize(ptr->fonte, ptr->destino, ptr->buffsize);

    // Guardar data/hora
    time_t tempoAtual;
    time(&tempoAtual);
    char *t = ctime(&tempoAtual);
    if (t[strlen(t) - 1] == '\n') t[strlen(t) - 1] = '\0';

    // Guardar no vetor circular
    snprintf(historico[indice_copias % MAX_COPIAS], 130, "%s %s", t, ptr->fonte);
    indice_copias++;

    free(ptr);
    return NULL;
}

// Mostrar histórico das cópias
void listar_copias() {
    printf("Histórico de cópias:\n");
    for (int i = 0; i < indice_copias && i < MAX_COPIAS; i++) {
        printf("%s\n", historico[i]);
    }
}

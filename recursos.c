#include <stdio.h>
#include <time.h>

// Variáveis globais para guardar o tempo de início
static clock_t clock_inicio;
static time_t tempo_inicio;

// Chamar isto no início do main
void init_tempo_shell() {
    clock_inicio = clock();
    tempo_inicio = time(NULL);
}

// Função chamada pelo comando 'recursos'
void mostrar_recursos() {
    clock_t clock_atual = clock();
    time_t tempo_atual = time(NULL);

    double tempo_cpu = (double)(clock_atual - clock_inicio) / CLOCKS_PER_SEC;
    double tempo_total = difftime(tempo_atual, tempo_inicio);

    printf("Recursos usados pelo SOSHELL:\n");
    printf("- Tempo de CPU (clock): %.2f segundos\n", tempo_cpu);
    printf("- Tempo decorrido (real): %.0f segundos\n", tempo_total);
}

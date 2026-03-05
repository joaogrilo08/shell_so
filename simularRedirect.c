#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/wait.h>  // Para wait() e macros WIFEXITED, WEXITSTATUS
#include <string.h>
#include <stdlib.h>    // Para exit()

#define FILE_MODE (S_IRUSR | S_IWUSR)

// Função para executar comando com redirecionamento
void executar_com_redirect(const char *comando, char *args[], const char *input_file, const char *output_file) {
    int fd;

    // Abrir arquivo de entrada
    fd = open(input_file, O_RDONLY);
    if (fd < 0) {
        perror("open error");
        return;
    }

    // Redirecionar entrada padrão
    dup2(fd, STDIN_FILENO);
    close(fd);

    // Criar arquivo de saída
    fd = creat(output_file, FILE_MODE);
    if (fd < 0) {
        perror("creat error");
        return;
    }

    // Redirecionar saída padrão
    dup2(fd, STDOUT_FILENO);
    close(fd);

    // Executar o comando
    execvp(comando, args);
    perror("execvp error");
}

int main(int argc, char *argv[])
{
    if (argc < 2) {
        printf("Uso: %s [1|2]\n", argv[0]);
        printf("1 - grep sh < /etc/passwd > passwdshell.txt\n");
        printf("2 - wc -l -c < testRedirect.c > output.txt\n");
        return 1;
    }

    int pid = fork();
    if (pid < 0) {
        perror("fork error");
        return 1;
    }

    if (pid == 0) { // Processo filho
        if (strcmp(argv[1], "1") == 0) {
            // Simulação do grep
            char nome[] = "grep";
            char *args[] = {nome, "sh", NULL};
            executar_com_redirect(nome, args, "/etc/passwd", "passwdshell.txt");
        }
        else if (strcmp(argv[1], "2") == 0) {
            // Simulação do wc
            char nome[] = "wc";
            char *args[] = {nome, "-l", "-c", NULL};
            executar_com_redirect(nome, args, "testRedirect.c", "output.txt");
        }
        return 1; // Só chega aqui se houver erro
    }
    else { // Processo pai
        int status;
        wait(&status);
        printf("Comando executado com %s\n", 
               WIFEXITED(status) && WEXITSTATUS(status) == 0 ? "sucesso" : "erro");
    }

    return 0;
}
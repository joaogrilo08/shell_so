#include "shell.h"

/*
    parse . particiona o comando (armazenado em ptrLinha) em argumentos
    exemplo ptrLinha -> "ls  -l /etc/passwd & "
    O string contem caracteres e espaços e é terminado com um \0
*/

int parse(char *ptrLinha, char **args)
{
    int cnt = 0; // Inicializa o contador de argumentos

    while ('\0' != *ptrLinha)
    {
        // Ignorar espaços em branco e substituí-los por '\0'
        while (isspace((unsigned char)*ptrLinha))
            *ptrLinha++ = '\0';

        if (*ptrLinha != '\0') {
            *args++ = ptrLinha; // Salva o argumento
            cnt++;              // Incrementa o contador
        }

        // Avança até o próximo espaço ou fim da linha
        while ((*ptrLinha != '\0') && (!isspace((unsigned char)*ptrLinha)))
            ptrLinha++;
    }

    *args = NULL; // Define o último argumento como NULL
    return cnt;   // Retorna o número de argumentos
}
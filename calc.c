#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "shell.h"

#define EPSILON 1.0e-16

void calc(char *value1, char *op, char *value2)
{
    double operand1, operand2, result;
    char operator;

    // Converter strings para doubles
    operand1 = atof(value1);
    operand2 = atof(value2);
    operator = op[0];

    // Imprimir os valores de entrada formatados
    printf("Resultado calc %.3f %c %.3f = ", operand1, operator, operand2);

    // Realizar a operação apropriada
    switch(operator) {
        case '+':
            result = operand1 + operand2;
            break;

        case '-':
            result = operand1 - operand2;
            break;

        case '*':
            result = operand1 * operand2;
            break;

        case '/':
            // Verificar divisão por zero
            if (fabs(operand2) < EPSILON) {
                printf("Erro: Divisão por zero!\n");
                return;
            }
            result = operand1 / operand2;
            break;

        case '^':
            result = pow(operand1, operand2);
            break;

        default:
            printf("Erro: Operador inválido! Use +, -, *, / ou ^\n");
            return;
    }

    // Imprimir o resultado
    printf("%.3f\n", result);
}

void bits(char *op1, char *op, char *op2)
{
    unsigned short operand1, operand2, result;
    char operator;

    // Converter strings para unsigned short
    operand1 = (unsigned short)atoi(op1);
    operator = op[0];

    // Caso especial para operador unário ~
    if (operator == '~') {
        result = ~operand1;
        printf("Resultado bits ~%u = %u\n", operand1, result);
        // Mostrar também em binário para melhor visualização
        printf("Binário: ~%04x = %04x\n", operand1, result);
        return;
    }

    // Para operadores binários
    operand2 = (unsigned short)atoi(op2);

    // Realizar a operação apropriada
    switch(operator) {
        case '&':
            result = operand1 & operand2;
            break;

        case '^':
            result = operand1 ^ operand2;
            break;

        case '|':
            result = operand1 | operand2;
            break;

        case '<': // Para <<
            if (op[1] != '<') {
                printf("Erro: Operador inválido! Use <<\n");
                return;
            }
            result = operand1 << operand2;
            break;

        case '>': // Para >>
            if (op[1] != '>') {
                printf("Erro: Operador inválido! Use >>\n");
                return;
            }
            result = operand1 >> operand2;
            break;

        default:
            printf("Erro: Operador inválido! Use &, |, ^, ~, << ou >>\n");
            return;
    }

    // Imprimir resultado em decimal e hexadecimal
    printf("Resultado bits %u %s %u = %u\n", operand1, op, operand2, result);
    printf("Hexadecimal: %04x %s %04x = %04x\n", operand1, op, operand2, result);
}
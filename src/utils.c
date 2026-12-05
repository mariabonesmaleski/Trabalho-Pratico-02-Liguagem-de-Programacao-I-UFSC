#include "../include/utils.h"
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

void limpar_tela()
{
    system("clear");
}

void formatar_maiuscula(char *str)
{
    for(int i = 0; i < strlen(str); i++){ //utiliza o strlen pq ele retorna a quantidade de caracteres existentes na string sem contar o \0
        *(str+i) = toupper(*(str+i));
    }
}

void retirar_enter(char *str)
{
    *(str+strlen(str)-1) = '\0'; //a função usa o strlen para determinar o tamanho da string e substituir a quebra de linha (\n) pelo \0 (por isso é usado o menos um)
}

void mostrar_mensagem(char *mensagem)
{
    printf("\n*** %s ***\n", mensagem);
    getchar();
}
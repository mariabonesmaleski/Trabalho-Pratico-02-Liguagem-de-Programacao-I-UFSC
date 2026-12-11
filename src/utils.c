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

int verificar_data_valida(data_t data)
{
    if(data.ano >= 1980 && data.ano <= 2100){

        if(data.mes == 1 || data.mes == 3 || data.mes == 5 || data.mes == 7 || data.mes == 8 || data.mes == 10 || data.mes == 12){
            if(data.dia >= 1 && data.dia <= 31){
                return 1;
            }
        }
        else if(data.mes == 4 || data.mes == 6 || data.mes == 9 || data.mes == 11){
            if(data.dia >= 1 && data.dia <= 30){
                return 1;
            }
        }
        else if(data.mes == 2){
            if((data.ano % 400 == 0) || (data.ano % 4 == 0 && data.ano % 100 != 0)){
                if(data.dia >= 1 && data.dia <= 29){
                    return 1;
                }
            }
            else{
                if(data.dia >= 1 && data.dia <= 28){
                    return 1;
                }
            }
        }
    }

    return 0;
}

int verificar_data_menor(data_t data_inicial, data_t data_final)
{
    if((data_final.ano > data_inicial.ano) || (data_final.ano == data_inicial.ano && data_final.mes > data_inicial.mes) || (data_final.ano == data_inicial.ano && data_final.mes == data_inicial.mes && data_final.dia >= data_inicial.dia)){
        return 1;
    }
    return 0;
}


    

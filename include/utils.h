#ifndef UTILS_H
#define UTILS_H

#include "tipos.h"

void limpar_tela();
void formatar_maiuscula(char *str);
void retirar_enter(char *str);
void mostrar_mensagem(char *mensagem);
int verificar_data_valida(data_t data);
int verificar_data_menor(data_t data_inicial, data_t data_final);

#endif
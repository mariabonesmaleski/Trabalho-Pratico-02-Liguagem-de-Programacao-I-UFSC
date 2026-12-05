#ifndef LISTAS_H
#define LISTAS_H

#include "tipos.h"

void inicializar_lista_viaturas(controle_lista_viaturas_t *viaturas);
void inicializar_lista_ocorrencias(controle_lista_ocorrencias_t *ocorrencias);

// Criar novo dado
viatura_t criar_nova_viatura(controle_lista_viaturas_t *codigo);
ocorrencia_t criar_nova_ocorrencia();

// Criar novo nó
no_viatura_t *criar_novo_no_viatura(viatura_t viatura);
no_ocorrencia_t *criar_novo_no_ocorrencia(ocorrencia_t ocorrencia);

// Inserir nó na lista
void inserir_no_lista_viatura(controle_lista_viaturas_t *controle, no_viatura_t *no_viatura);
void inserir_no_lista_ocorrencia(controle_lista_ocorrencias_t *controle, no_ocorrencia_t *no_ocorrencia);

// Automatização dos codigos
int encontrar_maior_cod_viaturas(controle_lista_viaturas_t *controle);
int encontrar_maior_cod_ocorrencias(controle_lista_ocorrencias_t *controle);

#endif
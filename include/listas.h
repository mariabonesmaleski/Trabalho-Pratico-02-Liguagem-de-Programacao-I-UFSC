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

// Excluir item da lista
void excluir_item_viatura(controle_lista_viaturas_t *controle, controle_lista_ocorrencias_t *lista_ocorrencias, u_int codigo);
void excluir_item_ocorrencia(controle_lista_ocorrencias_t *controle, u_int codigo);
void excluir_ocorrencias_vinculadas(controle_lista_ocorrencias_t *controle, u_int codigo);
void cancelar_item_atendimento(controle_lista_ocorrencias_t *lista_ocorrencias, controle_lista_viaturas_t *lista_viaturas, u_int codigo);

// Alterar status na lista
void alterar_status_viatura(controle_lista_viaturas_t *lista, u_int codigo);
void realizar_atendimento(controle_lista_ocorrencias_t *lista_ocorrencias, controle_lista_viaturas_t *lista_viaturas, u_int codigo);
int troca_viatura_vincula(controle_lista_viaturas_t *lista_viatura, controle_lista_ocorrencias_t *lista_ocorrencias, u_int codigo);

//auxiliares
int encontrar_maior_cod_viaturas(controle_lista_viaturas_t *controle);
int encontrar_maior_cod_ocorrencias(controle_lista_ocorrencias_t *controle);
int verificar_viatura_vinculada(controle_lista_ocorrencias_t *lista_ocorrencias, u_int codigo);





#endif
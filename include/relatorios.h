#ifndef RELATORIOS_H
#define RELATORIOS_H

#include "tipos.h"
#include <stdio.h>
#include <string.h>

// Mostrar dados
void mostrar_dados_viatura(viatura_t viatura, FILE *fp);
void mostrar_dados_ocorrencia(ocorrencia_t ocorrencia, FILE *fp);

// Relatorios viaturas
void listar_viaturas(no_viatura_t *lista);
void listar_viaturas_ativas(no_viatura_t *lista);
void listar_viaturas_modelo(no_viatura_t *lista, string modelo);
no_viatura_t *listar_viatura_codigo_recursiva(no_viatura_t *lista, u_int codigo);

// Relatorios ocorrências
void listar_ocorrencias(no_ocorrencia_t *lista);
void listar_ocorrencias_atendidas(no_ocorrencia_t *lista);
void listar_ocorrencias_pendentes(no_ocorrencia_t *lista);
void listar_ocorrencias_crime(no_ocorrencia_t *lista, string crime);
no_ocorrencia_t *listar_ocorrencia_codigo_recursiva(no_ocorrencia_t *lista, u_int codigo);

// Relatorios atendimento
void listar_ocorrencias_atendidas_viatura(no_ocorrencia_t *lista, u_int codigo);
void listar_ocorrencias_atendidas_crime(no_ocorrencia_t *lista, string crime);
void listar_ocorrencias_atendidas_data(no_ocorrencia_t *lista, data_t data_inicial, data_t data_final);


#endif
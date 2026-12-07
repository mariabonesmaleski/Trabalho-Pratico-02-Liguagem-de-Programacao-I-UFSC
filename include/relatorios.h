#ifndef RELATORIOS_H
#define RELATORIOS_H

#include "tipos.h"
#include <stdio.h>

// Mostrar dados
void mostrar_dados_viatura(viatura_t viatura, FILE *fp);
void mostrar_dados_ocorrencia(ocorrencia_t ocorrencia, FILE *fp);

// Relatorios viaturas
void listar_viaturas(no_viatura_t *lista);
void listar_viaturas_ativas(no_viatura_t *lista);
void listar_viaturas_modelo(no_viatura_t *lista, string modelo);
void listar_viatura_codigo(no_viatura_t *lista, u_int codigo); //mudar para recursiva depois

// Relatorios ocorrências
void listar_ocorrencias(no_ocorrencia_t *lista);
void listar_ocorrencias_atendidas(no_ocorrencia_t *lista);
void listar_ocorrencias_pendentes(no_ocorrencia_t *lista);
void listar_ocorrencias_crime(no_ocorrencia_t *lista, string crime);
void listar_ocorrencia_codigo(no_ocorrencia_t *lista, u_int codigo); //mudar para recursiva depois

#endif
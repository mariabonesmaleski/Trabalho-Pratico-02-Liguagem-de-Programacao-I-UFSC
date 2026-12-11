#ifndef ARQUIVOS_H
#define ARQUIVOS_H

#include "tipos.h"

// Salvar dados
void salvar_dados_viatura(no_viatura_t *viatura);
void salvar_dados_ocorrencia(no_ocorrencia_t *ocorrencia);

// Ler dados
void ler_dados_viatura(controle_lista_viaturas_t *controle);
void ler_dados_ocorrencia(controle_lista_ocorrencias_t *controle);

// Exportar dados
void exportar_dados_viatura_txt(no_viatura_t *viatura, string nome_arq);
void exportar_dados_viatura_csv(no_viatura_t *viatura, string nome_arq);
void exportar_dados_viatura_html(no_viatura_t *viatura, string nome_arq);
void exportar_dados_ocorrencia_txt(no_ocorrencia_t *ocorrencia, string nome_arq);
void exportar_dados_ocorrencia_csv(no_ocorrencia_t *ocorrencia, string nome_arq);
void exportar_dados_ocorrencia_html(no_ocorrencia_t *ocorrencia, string nome_arq);
void exportar_dados_atendimentos_txt(no_ocorrencia_t *ocorrencia, string nome_arq);
void exportar_dados_atendimentos_csv(no_ocorrencia_t *ocorrencia, string nome_arq);
void exportar_dados_atendimentos_html(no_ocorrencia_t *ocorrencia, string nome_arq);

#endif
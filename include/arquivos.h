#ifndef ARQUIVOS_H
#define ARQUIVOS_H

#include "tipos.h"

// Salvar dados
void salvar_dados_viatura(no_viatura_t *viatura);
void salvar_dados_ocorrencia(no_ocorrencia_t *ocorrencia);

// Ler dados
void ler_dados_viatura(controle_lista_viaturas_t *controle);
void ler_dados_ocorrencia(controle_lista_ocorrencias_t *controle);


#endif
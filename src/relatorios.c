#include "../include/relatorios.h"
#include "../include/confg.h"
#include <stdio.h>
#include <string.h>

void mostrar_dados_viatura(viatura_t viatura, FILE *fp)
{
    printf("Código.....................: %u\n", viatura.cod_viatura);
    printf("Tipo.......................: %s\n", viatura.tipo_viatura);
    printf("Fabricante.................: %s\n", viatura.fabricante);
    printf("Modelo.....................: %s\n", viatura.modelo);
    printf("Ano de fabricação..........: %u\n", viatura.ano_fabricacao);
    printf("Valor......................: %2.f\n", viatura.valor_viatura);
    printf("Status.....................: %s\n\n", viatura.status);
}

void mostrar_dados_ocorrencia(ocorrencia_t ocorrencia, FILE *fp)
{
    printf("Código.....................: %u\n", ocorrencia.cod_ocorrencia);
    printf("Crime......................: %s\n", ocorrencia.tipo_ocorrencia);
    printf("Data da ocorrẽncia.........: %u/%u/%u\n", ocorrencia.data_ocorrencia.dia, ocorrencia.data_ocorrencia.mes, ocorrencia.data_ocorrencia.ano);
    printf("Nome.......................: %s\n", ocorrencia.nome_ocorrencia);
    if(ocorrencia.cod_viatura_ocorrencia == 0){
        printf("Viatura vinculada..........: AINDA NÃO HÁ VIATURA VINCULADA\n");
    }
    else{
        printf("Viatura vinculada..........: %i\n", ocorrencia.cod_viatura_ocorrencia);
    }
    printf("Status.....................: %s\n\n", ocorrencia.status_ocorrencia);
}

// Relatorios viaturas
void listar_viaturas(no_viatura_t *lista)
{
    for(lista; lista != NULL; lista = lista->prox){
        mostrar_dados_viatura(lista->viatura, stdout);
    }
}

void listar_viaturas_ativas(no_viatura_t *lista) //falta fazer a verificação
{
    for(lista; lista != NULL; lista = lista->prox){
        if(strcmp(lista->viatura.status, STATUS_ATIVO) == 0){ 
            mostrar_dados_viatura(lista->viatura, stdout);
        }
    }
}
void listar_viaturas_modelo(no_viatura_t *lista, string modelo) // falta fazer a verificação
{
    for(lista; lista != NULL; lista = lista->prox){
        if(strcmp(lista->viatura.modelo, modelo) == 0){
            mostrar_dados_viatura(lista->viatura, stdout);
        }
    }
}

void listar_viatura_codigo(no_viatura_t *lista, u_int codigo)
{
    //fazer função recursiva depois
}

// Relatorios ocorrências
void listar_ocorrencias(no_ocorrencia_t *lista) // falta fazer a verificação
{
    for(lista; lista != NULL; lista = lista->prox){
        mostrar_dados_ocorrencia(lista->ocorrencia, stdout);
    }
}

void listar_ocorrencias_atendidas(no_ocorrencia_t *lista) // falta fazer a verificação
{
    for(lista; lista != NULL; lista = lista->prox){
        if(strcmp(lista->ocorrencia.status_ocorrencia, STATUS_ATENDIDO)== 0){
            mostrar_dados_ocorrencia(lista->ocorrencia, stdout);
        }
    }
}

void listar_ocorrencias_pendentes(no_ocorrencia_t *lista) // falta fazer a verificação
{
    for(lista; lista != NULL; lista = lista->prox){
        if(strcmp(lista->ocorrencia.status_ocorrencia, STATUS_PENDENTE)== 0){
            mostrar_dados_ocorrencia(lista->ocorrencia, stdout);
        }
    }
}

void listar_ocorrencias_crime(no_ocorrencia_t *lista, string crime) // falta fazer a verificação
{
    for(lista; lista != NULL; lista = lista->prox){
        if(strcmp(lista->ocorrencia.tipo_ocorrencia, crime)== 0){
            mostrar_dados_ocorrencia(lista->ocorrencia, stdout);
        }
    }
}

void listar_ocorrencia_codigo(no_ocorrencia_t *lista, u_int codigo) //depois fazer recursiva
{

}


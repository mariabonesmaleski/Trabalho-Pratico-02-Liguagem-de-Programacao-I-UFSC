#include "../include/relatorios.h"
#include "../include/confg.h"
#include "../include/utils.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void mostrar_dados_viatura(viatura_t viatura, FILE *fp)
{
    printf("Código.....................: %u\n", viatura.cod_viatura);
    printf("Tipo.......................: %s\n", viatura.tipo_viatura);
    printf("Fabricante.................: %s\n", viatura.fabricante);
    printf("Modelo.....................: %s\n", viatura.modelo);
    printf("Ano de fabricação..........: %u\n", viatura.ano_fabricacao);
    printf("Valor......................: %.2f\n", viatura.valor_viatura);
    printf("Status.....................: %s\n\n", viatura.status);
}

void mostrar_dados_ocorrencia(ocorrencia_t ocorrencia, FILE *fp)
{
    printf("Código.....................: %u\n", ocorrencia.cod_ocorrencia);
    printf("Crime......................: %s\n", ocorrencia.tipo_ocorrencia);
    printf("Data da ocorrência.........: %u/%u/%u\n", ocorrencia.data_ocorrencia.dia, ocorrencia.data_ocorrencia.mes, ocorrencia.data_ocorrencia.ano);
    printf("Nome.......................: %s\n", ocorrencia.nome_ocorrencia);
    if(ocorrencia.cod_viatura_ocorrencia == 0){
        printf("Viatura vinculada..........: AINDA NÃO HÁ VIATURA VINCULADA\n");
    }
    else{
        printf("Viatura vinculada..........: %u\n", ocorrencia.cod_viatura_ocorrencia);
    }
    printf("Status.....................: %s\n\n", ocorrencia.status_ocorrencia);
}

// Relatorios viaturas
void listar_viaturas(no_viatura_t *lista)
{
    int controle = 0;

    for(lista; lista != NULL; lista = lista->prox){
        mostrar_dados_viatura(lista->viatura, stdout);
        controle = 1;
    }

    if(controle == 0){
        printf("\nERRO: Não existem viaturas cadastradas no momento.\n");
    }
}

void listar_viaturas_ativas(no_viatura_t *lista) 
{
    int controle = 0;

    for(lista; lista != NULL; lista = lista->prox){
        if(strcmp(lista->viatura.status, STATUS_ATIVO) == 0){ 
            mostrar_dados_viatura(lista->viatura, stdout);
            controle = 1;
        }
    }

    if(controle == 0){
        printf("\nERRO: Não existem viaturas ativas no momento.\n");
    }
}
void listar_viaturas_modelo(no_viatura_t *lista, string modelo) 
{
    int controle = 0;

    for(lista; lista != NULL; lista = lista->prox){
        if(strcmp(lista->viatura.modelo, modelo) == 0){
            mostrar_dados_viatura(lista->viatura, stdout);
            controle = 1;
        }
    }

    if(controle == 0){
        printf("\nERRO: Não existem viaturas de modelo %s cadastradas.\n", modelo);
    }
}

no_viatura_t *listar_viatura_codigo_recursiva(no_viatura_t *lista, u_int codigo)
{
    if(lista == NULL) return NULL;
    
    if(lista->viatura.cod_viatura == codigo) return lista;

    return listar_viatura_codigo_recursiva(lista->prox, codigo);
}

// Relatorios ocorrências
void listar_ocorrencias(no_ocorrencia_t *lista) 
{
    int controle = 0;

    for(lista; lista != NULL; lista = lista->prox){
        mostrar_dados_ocorrencia(lista->ocorrencia, stdout);
        controle = 1;
    }

    if(controle == 0){
        printf("\nERRO: Não existem ocorrências cadastradas no momento.\n");
    }
}

void listar_ocorrencias_atendidas(no_ocorrencia_t *lista) 
{
    int controle = 0;

    for(lista; lista != NULL; lista = lista->prox){
        if(strcmp(lista->ocorrencia.status_ocorrencia, STATUS_ATENDIDO)== 0){
            mostrar_dados_ocorrencia(lista->ocorrencia, stdout);
            controle = 1;
        }
    }

    if(controle == 0){
        printf("\nERRO: Não existem ocorrências atendidas no momento.\n");
    }
}

void listar_ocorrencias_pendentes(no_ocorrencia_t *lista) 
{
    int controle = 0;
    for(lista; lista != NULL; lista = lista->prox){
        if(strcmp(lista->ocorrencia.status_ocorrencia, STATUS_PENDENTE)== 0){
            mostrar_dados_ocorrencia(lista->ocorrencia, stdout);
            controle = 1;
        }
    }

    if(controle == 0){
        printf("\nERRO: Não existem ocorrências pendentes no momento.\n");
    }
}

void listar_ocorrencias_crime(no_ocorrencia_t *lista, string crime) 
{
    int controle = 0;

    for(lista; lista != NULL; lista = lista->prox){
        if(strcmp(lista->ocorrencia.tipo_ocorrencia, crime)== 0){
            mostrar_dados_ocorrencia(lista->ocorrencia, stdout);
            controle = 1;
        }
    }

    if(controle == 0){
        printf("\nERRO: Não existem ocorrências do crime %s cadastradas.\n", crime);
    }
}

no_ocorrencia_t *listar_ocorrencia_codigo_recursiva(no_ocorrencia_t *lista, u_int codigo)
{
    if(lista == NULL) return NULL;
    
    if(lista->ocorrencia.cod_ocorrencia == codigo) return lista;

    return listar_ocorrencia_codigo_recursiva(lista->prox, codigo);
}

// Relatorios atendimento
void listar_ocorrencias_atendidas_viatura(no_ocorrencia_t *lista, u_int codigo) 
{
    int controle = 0;
    int controle_pendentes = 0;

    for(lista; lista != NULL; lista = lista->prox){
        if(lista->ocorrencia.cod_viatura_ocorrencia == codigo){
            controle = 1;

            if(strcmp(lista->ocorrencia.status_ocorrencia, STATUS_ATENDIDO)== 0){
                mostrar_dados_ocorrencia(lista->ocorrencia, stdout);
            }
            else{
                controle_pendentes = 1;
            }     
        }
    }

    if(controle == 0){
        printf("\nERRO: não foi possível localizar nunhuma ocorrência vinculada a viatura #%u no sistema.\n", codigo);
    }

    if(controle_pendentes == 1){
        printf("\nATENÇÃO: A viatura #%u também possui ocorrências pendentes!\n\n", codigo);
    }
}

void listar_ocorrencias_atendidas_crime(no_ocorrencia_t *lista, string crime)
{
    int controle = 0;
    int controle_pendentes = 0;

    for(lista; lista != NULL; lista = lista->prox){
        if(strcmp(lista->ocorrencia.tipo_ocorrencia, crime)== 0){
            controle = 1;

            if(strcmp(lista->ocorrencia.status_ocorrencia, STATUS_ATENDIDO)== 0){
                mostrar_dados_ocorrencia(lista->ocorrencia, stdout);
            }
            else{
               controle_pendentes = 1;
            }
        }
    }

    if(controle == 0){
        printf("\nERRO: Não existem ocorrências do crime %s cadastradas.\n", crime);
    }

    if(controle_pendentes == 1){
         printf("\nATENÇÃO: Também existem ocorrências do crime #%s pendentes!\n", crime);
    }
}

void listar_ocorrencias_atendidas_data(no_ocorrencia_t *lista, data_t data_inicial, data_t data_final)
{
    int validador_data_inicial, validador_data_final, validador_intervalo, data_menor, controle = 0;

    validador_data_inicial = verificar_data_valida(data_inicial);
    validador_data_final = verificar_data_valida(data_final);

    if(validador_data_inicial == 0){
        printf("\nERRO: A data inicial informada não é válida!\n");
        return;
    }

    if(validador_data_final == 0){
        printf("\nERRO: A data final informada não é válida!\n");
        return;
    }

    validador_intervalo = verificar_data_menor(data_inicial, data_final);

    if(validador_intervalo == 0){
        printf("\nERRO: O intervalo informado não é valido!\n");
        return;
    }
    
    for(lista; lista != NULL; lista = lista->prox){
        data_menor = verificar_data_menor(data_inicial, lista->ocorrencia.data_ocorrencia);

        if(data_menor == 1){
            data_menor = verificar_data_menor(lista->ocorrencia.data_ocorrencia, data_final);
            
            if(data_menor == 1){
                if(strcmp(lista->ocorrencia.status_ocorrencia, STATUS_ATENDIDO)== 0){
                    controle = 1;
                    mostrar_dados_ocorrencia(lista->ocorrencia, stdout);
                }
            }
        }
    }

    if(controle == 0){
        printf("\nERRO: Não existem ocorrências atendidas para esse intervalo de data!!\n");
    }

}

#include "../include/listas.h"
#include "../include/confg.h"
#include "../include/utils.h"
#include "../include/arquivos.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void inicializar_lista_viaturas(controle_lista_viaturas_t *viaturas)
{
    viaturas->primeiro = NULL;
    viaturas->ultimo = NULL;
}

void inicializar_lista_ocorrencias(controle_lista_ocorrencias_t *ocorrencias)
{
    ocorrencias->primeiro = NULL;
    ocorrencias->ultimo = NULL;
}

// Criar novo dado
viatura_t criar_nova_viatura(controle_lista_viaturas_t *codigo) //falta testar se as variaveis automaticas estão funcionando

{
    viatura_t viatura;

    viatura.cod_viatura = encontrar_maior_cod_viaturas(codigo)+1;
    printf("Código.....................: %u\n", viatura.cod_viatura); 
    
    printf("Tipo.......................: ");
    fgets(viatura.tipo_viatura, T_STR, stdin);
    formatar_maiuscula(viatura.tipo_viatura);
    retirar_enter(viatura.tipo_viatura);
    
    printf("Fabricante.................: ");
    fgets(viatura.fabricante, T_STR, stdin);
    formatar_maiuscula(viatura.fabricante);
    retirar_enter(viatura.fabricante);

    printf("Modelo.....................: ");
    fgets(viatura.modelo, T_STR, stdin);
    formatar_maiuscula(viatura.modelo);
    retirar_enter(viatura.modelo);

    printf("Ano de fabricação..........: ");
    scanf("%u", &viatura.ano_fabricacao);

    printf("Valor......................: ");
    scanf("%f", &viatura.valor_viatura);
    getchar();
    
    strcpy(viatura.status, STATUS_ATIVO);

    return viatura;
}

ocorrencia_t criar_nova_ocorrencia(controle_lista_ocorrencias_t *codigo) //falta testar se atribuição automatica esta funcionando
{
    ocorrencia_t ocorrencia;
    
    ocorrencia.cod_ocorrencia = encontrar_maior_cod_ocorrencias(codigo)+1;
    printf("Código.....................: %u\n", ocorrencia.cod_ocorrencia); 
    
    printf("Crime......................: ");
    fgets(ocorrencia.tipo_ocorrencia, T_STR, stdin);
    formatar_maiuscula(ocorrencia.tipo_ocorrencia);
    retirar_enter(ocorrencia.tipo_ocorrencia);

    printf("Data da ocorrẽncia.........: ");
    scanf("%u/%u/%u", &ocorrencia.data_ocorrencia.dia, &ocorrencia.data_ocorrencia.mes, &ocorrencia.data_ocorrencia.ano);
    getchar();

    printf("Nome.......................: ");
    fgets(ocorrencia.nome_ocorrencia, T_STR, stdin);
    formatar_maiuscula(ocorrencia.nome_ocorrencia);
    retirar_enter(ocorrencia.nome_ocorrencia);

    ocorrencia.cod_viatura_ocorrencia = 0; //ainda não possui viatura vinculada

    strcpy(ocorrencia.status_ocorrencia, STATUS_PENDENTE);
    
    return ocorrencia;
}

// Criar novo nó
no_viatura_t *criar_novo_no_viatura(viatura_t viatura)
{
    no_viatura_t *novo_no;

    novo_no = malloc(sizeof(no_viatura_t));

    if(!novo_no) return NULL;

    novo_no->viatura = viatura;
    novo_no->prox = NULL;

    return novo_no;
}

no_ocorrencia_t *criar_novo_no_ocorrencia(ocorrencia_t ocorrencia)
{
    no_ocorrencia_t *novo_no;

    novo_no = malloc(sizeof(no_ocorrencia_t));

    if(!novo_no) return NULL;

    novo_no->ocorrencia = ocorrencia;
    novo_no->prox = NULL;

    return novo_no;
}

// Inserir nó na lista
void inserir_no_lista_viatura(controle_lista_viaturas_t *controle, no_viatura_t *no_viatura)
{
    if(no_viatura == NULL){
        printf("\nErro: não foi possível alocar a viatura na lista!\n");
        return;
    }

    if(!controle->primeiro && !controle->ultimo){ //se a lista estiver vazia, tanto o primeiro quanto o ultimo recebem o nó
        controle->primeiro = controle->ultimo = no_viatura;
    }
    else{ //caso a lista ja tenha um nó
        controle->ultimo->prox = no_viatura;
        controle->ultimo = no_viatura; //é necessario ajustar para saber qual é o ultimo para a proxima inserção
    }
}

void inserir_no_lista_ocorrencia(controle_lista_ocorrencias_t *controle, no_ocorrencia_t *no_ocorrencia)
{
    if(no_ocorrencia == NULL){
        printf("\nErro: não foi possível alocar a ocorrência na lista!\n");
        return;
    }

    if(!controle->primeiro && !controle->ultimo){
        controle->primeiro = controle->ultimo = no_ocorrencia;
    }
    else{
        controle->ultimo->prox = no_ocorrencia;
        controle->ultimo = no_ocorrencia;
    }
}

// Excluir item da lista
void excluir_item_viatura(controle_lista_viaturas_t *controle, controle_lista_ocorrencias_t *lista_ocorrencias, u_int codigo) //falta testar
{
    no_viatura_t *excluir = NULL, *anterior = NULL;
    string confirmar;

    excluir = controle->primeiro;

    while(excluir != NULL && excluir->viatura.cod_viatura != codigo){
        anterior = excluir;
        excluir = excluir->prox;
    }

    if(excluir == NULL){
        printf("Viatura #%u não encontrada!\n", codigo);
        return;
    }

    if(verificar_viatura_vinculada(lista_ocorrencias, codigo) == 1){
        printf("Não é possível excluir a viatura #%u, pois ela possui ocorrências vinculadas!\n", codigo);
        return;
    }

    printf("Deseja realmente excluir viatura #%u (sim/não)? ", codigo);
    fgets(confirmar, T_STR, stdin);
    formatar_maiuscula(confirmar);
    retirar_enter(confirmar);

    if(strcmp(confirmar, "SIM")== 0){
        if(anterior == NULL){
            controle->primeiro = excluir->prox;
        }
        else{
            anterior->prox = excluir->prox;
        }
        
        if(excluir == controle->ultimo){
            controle->ultimo = anterior;
        }
        free(excluir);
        salvar_dados_viatura(controle->primeiro);
        printf("Exclusão realizada com sucesso!\n");
    }
    else{
        printf("Exclusão cancelada!\n");
    }
}

void excluir_item_ocorrencia(controle_lista_ocorrencias_t *controle, u_int codigo) //falta testar
{
    no_ocorrencia_t *excluir = NULL, *anterior = NULL;
    string confirmar;

    excluir = controle->primeiro;

    while(excluir != NULL && excluir->ocorrencia.cod_ocorrencia != codigo){
        anterior = excluir;
        excluir = excluir->prox;
    }

    if(excluir == NULL){
        printf("Ocorrência #%u não encontrada!\n", codigo);
        return;
    }

    printf("Deseja realmente excluir ocorrência #%u (sim/não)? ", codigo);
    fgets(confirmar, T_STR, stdin);
    formatar_maiuscula(confirmar);
    retirar_enter(confirmar);

    if(strcmp(confirmar, "SIM")== 0){
        if(anterior == NULL){
            controle->primeiro = excluir->prox;
        }
        else{
            anterior->prox = excluir->prox;
        }
        
        if(excluir == controle->ultimo){
            controle->ultimo = anterior;
        }
        free(excluir);
        salvar_dados_ocorrencia(controle->primeiro);
        printf("Exclusão realizada com sucesso!\n");
    }
    else{
        printf("Exclusão cancelada!\n");
    }
}

// Alterar status na lista
void alterar_status_viatura(controle_lista_viaturas_t *lista, u_int codigo)
{
    string confirmar;
    no_viatura_t *viatura = NULL;

    viatura = lista->primeiro;

    for(viatura; viatura != NULL; viatura = viatura->prox){
        if(viatura->viatura.cod_viatura == codigo){
            if(strcmp(viatura->viatura.status, STATUS_ATIVO)== 0){
                printf("\nDeseja realmente alterar o status da viatura #%u para baixado(sim/não)? ", codigo);
                fgets(confirmar, T_STR, stdin);
                formatar_maiuscula(confirmar);
                retirar_enter(confirmar);

                if(strcmp(confirmar, "SIM")== 0){
                    strcpy(viatura->viatura.status, STATUS_BAIXADO);
                    printf("\nStatus da viatura #%u alterado com sucesso!\n", codigo);
                    salvar_dados_viatura(lista->primeiro);
                }
            }
            else{
                printf("\nA viatura #%u já está baixada!\n", codigo);
            }
            return;
        }
    }

    printf("\nERRO: não foi possível localizar a viatura de código #%u no sistema.\n", codigo);
}

// auxiliares
int encontrar_maior_cod_viaturas(controle_lista_viaturas_t *controle)
{
    int maior = 0;
    no_viatura_t *aux = NULL;

    aux = controle->primeiro;

    while(aux != NULL){
        if(aux->viatura.cod_viatura > maior){
            maior = aux->viatura.cod_viatura;
        }
        aux = aux->prox;
    }

    return maior;
}

int encontrar_maior_cod_ocorrencias(controle_lista_ocorrencias_t *controle)
{
    int maior = 0;
    no_ocorrencia_t *aux = NULL;

    aux = controle->primeiro;

    while(aux != NULL){
        if(aux->ocorrencia.cod_ocorrencia > maior){
            maior = aux->ocorrencia.cod_ocorrencia;
        }
        aux = aux->prox;
    }

    return maior;
}

int verificar_viatura_vinculada(controle_lista_ocorrencias_t *lista_ocorrencias, u_int codigo)
{
    no_ocorrencia_t *ocorrencia = NULL;
    ocorrencia = lista_ocorrencias->primeiro;

    for(ocorrencia; ocorrencia != NULL; ocorrencia = ocorrencia->prox){
        if(ocorrencia->ocorrencia.cod_viatura_ocorrencia == codigo){
            return 1;
        }
    }

    return 0;
}
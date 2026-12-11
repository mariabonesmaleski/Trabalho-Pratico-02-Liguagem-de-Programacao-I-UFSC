#include "../include/listas.h"
#include "../include/confg.h"
#include "../include/utils.h"
#include "../include/arquivos.h"
#include "../include/relatorios.h"
#include "../include/menus.h"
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
    data_t validar_data;
    int aux;
    
    ocorrencia.cod_ocorrencia = encontrar_maior_cod_ocorrencias(codigo)+1;
    printf("Código.....................: %u\n", ocorrencia.cod_ocorrencia); 
    
    printf("Crime......................: ");
    fgets(ocorrencia.tipo_ocorrencia, T_STR, stdin);
    formatar_maiuscula(ocorrencia.tipo_ocorrencia);
    retirar_enter(ocorrencia.tipo_ocorrencia);

    do{ 
        printf("Data da ocorrẽncia.........: ");
        scanf("%u/%u/%u", &validar_data.dia, &validar_data.mes, &validar_data.ano);
        getchar();
        aux = verificar_data_valida(validar_data);
        if(aux == 0){
            printf("\nERRO: A data informada não é valida!\n");
        }
    } while(aux == 0);
    ocorrencia.data_ocorrencia.dia = validar_data.dia;
    ocorrencia.data_ocorrencia.mes = validar_data.mes;
    ocorrencia.data_ocorrencia.ano = validar_data.ano;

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
void excluir_item_viatura(controle_lista_viaturas_t *controle, controle_lista_ocorrencias_t *lista_ocorrencias, u_int codigo)
{
    no_viatura_t *excluir = NULL, *anterior = NULL;
    no_ocorrencia_t *ocorrencias = NULL;
    string confirmar;
    int controle_viatura_vinculada = 0;

    excluir = controle->primeiro;
    ocorrencias = lista_ocorrencias->primeiro;

    while(excluir != NULL && excluir->viatura.cod_viatura != codigo){
        anterior = excluir;
        excluir = excluir->prox;
    }

    if(excluir == NULL){
        printf("\nERRO: não foi possível localizar a viatura de código #%u no sistema.\n", codigo);
        return;
    }

    if(verificar_viatura_vinculada(lista_ocorrencias, codigo) == 1){
        printf("\nATENÇÃO: A viatura #%u possui ocorrências vinculadas!\n", codigo);

        for(ocorrencias; ocorrencias != NULL; ocorrencias = ocorrencias->prox){
            if(ocorrencias->ocorrencia.cod_viatura_ocorrencia == codigo){
                mostrar_dados_ocorrencia(ocorrencias->ocorrencia, stdout);
            }
        }
        printf("\nA exclusão da viatura também removerá as ocorrências vinculadas.\n");
        controle_viatura_vinculada = 1;
    }

    printf("\nDeseja realmente excluir a viatura (sim/não)? ");
    fgets(confirmar, T_STR, stdin);
    formatar_maiuscula(confirmar);
    retirar_enter(confirmar);

    if(strcmp(confirmar, "SIM") == 0){
        if(anterior == NULL){
            controle->primeiro = excluir->prox;
        }
        else{
            anterior->prox = excluir->prox;
        }

        if(excluir == controle->ultimo){
            controle->ultimo = anterior;
        }

        if(controle_viatura_vinculada == 1){
            excluir_ocorrencias_vinculadas(lista_ocorrencias, codigo);
        }
        
        free(excluir);
        salvar_dados_viatura(controle->primeiro);
        printf("\nExclusão realizada com sucesso!\n");

    }
    else{
        printf("\nExclusão cancelada!\n");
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
        printf("\nERRO: não foi possível localizar a ocorrência de código #%u no sistema.\n", codigo);
        return;
    }

    printf("\nDeseja realmente excluir ocorrência #%u (sim/não)? ", codigo);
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
        printf("\nExclusão realizada com sucesso!\n");
    }
    else{
        printf("\nExclusão cancelada!\n");
    }
}

void excluir_ocorrencias_vinculadas(controle_lista_ocorrencias_t *controle, u_int codigo)
{
    no_ocorrencia_t *excluir = NULL, *anterior = NULL;
    no_ocorrencia_t *proximo = NULL;

    excluir = controle->primeiro;

    while(excluir != NULL){

        proximo = excluir->prox;

        if(excluir->ocorrencia.cod_viatura_ocorrencia == codigo){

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
        }
        else{
            anterior = excluir;
        }

        excluir = proximo;
    }

    salvar_dados_ocorrencia(controle->primeiro);
}


void cancelar_item_atendimento(controle_lista_ocorrencias_t *lista_ocorrencias, controle_lista_viaturas_t *lista_viaturas, u_int codigo)
{
    no_ocorrencia_t *ocorrencia = NULL;
    int opc_menu_cancelar;

    ocorrencia = listar_ocorrencia_codigo_recursiva(lista_ocorrencias->primeiro, codigo);

    if(ocorrencia != NULL){
        mostrar_dados_ocorrencia(ocorrencia->ocorrencia, stdout);

        do{
            opc_menu_cancelar = menu_cancelar_atendimento();

            switch(opc_menu_cancelar){
                case 1: if(strcmp(ocorrencia->ocorrencia.status_ocorrencia, STATUS_ATENDIDO) == 0){
                            strcpy(ocorrencia->ocorrencia.status_ocorrencia, STATUS_PENDENTE);
                            salvar_dados_ocorrencia(lista_ocorrencias->primeiro);
                            printf("\nStatus alterado com sucesso!\n");
                        }
                        else{
                            printf("\nERRO: Para realizar o atendimento da ocorrência acesse a opção 01 do menu de atendimento!\n");
                        }
                        break;

                case 2: if(ocorrencia->ocorrencia.cod_viatura_ocorrencia != 0){
                            troca_viatura_vincula(lista_viaturas, lista_ocorrencias, codigo);
                        }
                        else{
                            printf("\nERRO: Não existe viatura vinculada a esta ocorrência para realizar a troca!\n");
                        }
                        break;

                case 3: if(strcmp(ocorrencia->ocorrencia.status_ocorrencia, STATUS_ATENDIDO) == 0){
                            if(ocorrencia->ocorrencia.cod_viatura_ocorrencia != 0){
                                if(troca_viatura_vincula(lista_viaturas, lista_ocorrencias, codigo)== 1){
                                    strcpy(ocorrencia->ocorrencia.status_ocorrencia, STATUS_PENDENTE);
                                    salvar_dados_ocorrencia(lista_ocorrencias->primeiro);
                                    printf("\nStatus alterado para PENDENTE com sucesso!\n");
                                }
                            }
                            else{
                                printf("ERRO: Não existe viatura vinculada a esta ocorrência para realizar a troca!\n");
                            }
                        }
                        else{
                            printf("\nERRO: Para realizar o atendimento da ocorrência acesse a opção 01 do menu de atendimento!\n");
                        }
                        break;

                case 0: break;

                default:printf("\nERRO: Opção inválida!\n");
                        getchar();
                        break;
                    
            }
        } while(opc_menu_cancelar != 0);  
    }
    else{
        printf("\nATENÇÃO: Ocorrência não encontrada!\n");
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
                else{
                    printf("\nOperação cancelada!\n");
                }
            }
            else{
                printf("\nERRO: A viatura #%u já está baixada!\n", codigo);
            }
            return;
        }
    }

    printf("\nERRO: não foi possível localizar a viatura de código #%u no sistema.\n", codigo);
}

void realizar_atendimento(controle_lista_ocorrencias_t *lista_ocorrencias, controle_lista_viaturas_t *lista_viaturas, u_int codigo)
{
    no_viatura_t *viatura = NULL;
    no_ocorrencia_t *ocorrencia = NULL;
    u_int cod_viatura_vincular;
    string confirmar;

    ocorrencia = listar_ocorrencia_codigo_recursiva(lista_ocorrencias->primeiro, codigo);

    if(ocorrencia != NULL){
        mostrar_dados_ocorrencia(ocorrencia->ocorrencia, stdout);

        if(strcmp(ocorrencia->ocorrencia.status_ocorrencia, STATUS_PENDENTE)==0){
            if(ocorrencia->ocorrencia.cod_viatura_ocorrencia != 0){
                viatura = listar_viatura_codigo_recursiva(lista_viaturas->primeiro, ocorrencia->ocorrencia.cod_viatura_ocorrencia);
                    if(viatura != NULL){
                        if(strcmp(viatura->viatura.status, STATUS_ATIVO)==0){
                            printf("\nATENÇÃO: A ocorrência #%u já está vinculada à viatura #%u!\n", codigo, ocorrencia->ocorrencia.cod_viatura_ocorrencia);
                            printf("Deseja finalizar o atendimento (sim/não)? ");
                            fgets(confirmar, T_STR,stdin);
                            formatar_maiuscula(confirmar);
                            retirar_enter(confirmar);

                            if(strcmp(confirmar, "SIM")== 0){
                                strcpy(ocorrencia->ocorrencia.status_ocorrencia, STATUS_ATENDIDO);
                                printf("\nEste atendimento foi finalizado com sucesso!\n");
                                salvar_dados_ocorrencia(lista_ocorrencias->primeiro);
                            }
                            else{
                                printf("\nStatus de atendimento mantido como PENDENTE!\n");
                            }
                        }
                        else{
                            printf("\nERRO: Não é possivel finalizar o atendimento, pois a viatura #%u está baixada!\n", viatura->viatura.cod_viatura);
                        }
                    }
                    else{
                        printf("\nERRO: Não foi encontrada um viatura vinculada a ocorrência #%u!\n", ocorrencia->ocorrencia.cod_ocorrencia);
                        return;
                    }
            }
            else{
                printf("\nDigite o código da viatura que irá realizar o atendimento: ");
                scanf("%u", &cod_viatura_vincular);
                getchar();

                viatura = listar_viatura_codigo_recursiva(lista_viaturas->primeiro, cod_viatura_vincular);

                if(viatura != NULL){
                        mostrar_dados_viatura(viatura->viatura, stdout);

                        if(strcmp(viatura->viatura.status, STATUS_ATIVO)== 0){
                            printf("\nTem certeza que deseja vincular a viatura #%u a ocorrência #%u (sim/não)? ", cod_viatura_vincular, codigo);
                            fgets(confirmar, T_STR, stdin);
                            formatar_maiuscula(confirmar);
                            retirar_enter(confirmar);

                            if(strcmp(confirmar, "SIM")== 0){
                                ocorrencia->ocorrencia.cod_viatura_ocorrencia = viatura->viatura.cod_viatura;
                                printf("\nViatura #%u vinculada a ocorrência #%u com sucesso!\n", cod_viatura_vincular, codigo);
                                printf("\nDeseja mudar o status do atendimento para ATENDIDO (sim/não)? ");
                                fgets(confirmar, T_STR, stdin);
                                formatar_maiuscula(confirmar);
                                retirar_enter(confirmar);

                                if(strcmp(confirmar, "SIM")== 0){
                                    strcpy(ocorrencia->ocorrencia.status_ocorrencia, STATUS_ATENDIDO);
                                    printf("\nEste atendimento foi finalizado com sucesso!\n");
                                    salvar_dados_ocorrencia(lista_ocorrencias->primeiro);
                                }
                                else{
                                    printf("\nStatus de atendimento mantido como PENDENTE!\n");
                                    salvar_dados_ocorrencia(lista_ocorrencias->primeiro);
                                }
                            }
                            else{
                                printf("\nOperação cancelada!\n");
                            }
                        }
                        else{
                            printf("\nERRO: Não é possível vincular uma viatura baixada a uma ocorrência!\n");
                        }
                }
                else{
                    printf("\nERRO: não foi possível localizar a viatura de código #%u no sistema.\n", cod_viatura_vincular);
                }
            }
        }
        else{
            printf("\nERRO: O atendimento da ocorrência #%u já foi finalizado!\n", codigo);
        }
    }
    else{
        printf("\nERRO: não foi possível localizar a ocorrência de código #%u no sistema.\n", codigo);
    }
}

int troca_viatura_vincula(controle_lista_viaturas_t *lista_viaturas, controle_lista_ocorrencias_t *lista_ocorrencias, u_int codigo)
{
    no_viatura_t *viatura = NULL;
    no_ocorrencia_t *ocorrencia = NULL;
    u_int cod_viatura_vincular;
    string confirmar;

    printf("\nDigite o código da nova viatura que irá ser vinculada: ");
    scanf("%u", &cod_viatura_vincular);
    getchar();

    ocorrencia = listar_ocorrencia_codigo_recursiva(lista_ocorrencias->primeiro, codigo);
    viatura = listar_viatura_codigo_recursiva(lista_viaturas->primeiro, cod_viatura_vincular);

    if(ocorrencia == NULL){
        printf("\nERRO: Ocorrência não encontrada!\n");
        return 0;
    }

    if(viatura != NULL){
        mostrar_dados_viatura(viatura->viatura, stdout);

        if(strcmp(viatura->viatura.status, STATUS_ATIVO) == 0){
            if(viatura->viatura.cod_viatura != ocorrencia->ocorrencia.cod_viatura_ocorrencia){
                printf("\nTem certeza que deseja vincular a viatura #%u à ocorrência #%u (sim/não)? ", cod_viatura_vincular, codigo);
                fgets(confirmar, T_STR, stdin);
                formatar_maiuscula(confirmar);
                retirar_enter(confirmar);

                if(strcmp(confirmar, "SIM") == 0){
                    ocorrencia->ocorrencia.cod_viatura_ocorrencia = viatura->viatura.cod_viatura;
                    salvar_dados_ocorrencia(lista_ocorrencias->primeiro);
                    printf("\nViatura #%u vinculada à ocorrência #%u com sucesso!\n", cod_viatura_vincular, codigo);
                    return 1;
                }
                else{
                    printf("\nOperação cancelada!\n");
                }
            }
            else{
                printf("\nERRO: Esta viatura já está vinculada à ocorrência!\n");
            }
        }
        else{
            printf("\nERRO: Não é possível vincular uma viatura baixada a uma ocorrência!\n");
        }
    }
    else{
        printf("\nERRO: Viatura não encontrada!\n");
    }
    return 0;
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
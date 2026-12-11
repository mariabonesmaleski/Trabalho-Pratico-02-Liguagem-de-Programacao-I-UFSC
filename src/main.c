#include "../include/tipos.h"
#include "../include/utils.h"
#include "../include/menus.h"
#include "../include/listas.h"
#include "../include/relatorios.h"
#include "../include/arquivos.h"
#include "../include/confg.h"

#include <stdio.h>
#include <string.h>

int main()
{   
    controle_lista_viaturas_t lista_viaturas;
    controle_lista_ocorrencias_t lista_ocorrencias;

    //inicializar as listas:
    inicializar_lista_viaturas(&lista_viaturas);
    inicializar_lista_ocorrencias(&lista_ocorrencias);

    // Menus
    int opc_menu_principal, opc_menu_frota, opc_menu_ocorrencia, opc_menu_atendimento, 
    opc_submenu_frota, opc_submenu_ocorrencia, opc_submenu_atendimento, opc_exportar_viaturas,
    opc_exportar_ocorrencias, opc_exportar_atendimentos;

    u_int codigo;
    string modelo, crime, nome_arq, destino_arq;

    no_viatura_t *viatura = NULL;
    no_ocorrencia_t *ocorrencia = NULL;
    data_t data_inicial, data_final;

    limpar_tela();
    
    // Ler dados dos arquivos binários (falta testar)
    ler_dados_viatura(&lista_viaturas);
    ler_dados_ocorrencia(&lista_ocorrencias);

    do{
        limpar_tela();
        opc_menu_principal = menu_principal();

        switch(opc_menu_principal){
            case 1: do{
                        limpar_tela();
                        opc_menu_frota = menu_viaturas();

                        switch(opc_menu_frota){
                            case 1: limpar_tela();
                                    inserir_no_lista_viatura(&lista_viaturas, criar_novo_no_viatura(criar_nova_viatura(&lista_viaturas)));
                                    break;

                            case 2: do{
                                        limpar_tela();
                                        opc_submenu_frota = submenu_consulta_viaturas();

                                        switch(opc_submenu_frota){
                                            case 1: limpar_tela();
                                                    listar_viaturas(lista_viaturas.primeiro);
                                                    mostrar_mensagem("Pressione ENTER para continuar");
                                                    break;

                                            case 2: limpar_tela();
                                                    listar_viaturas_ativas(lista_viaturas.primeiro);
                                                    mostrar_mensagem("Pressione ENTER para continuar");
                                                    break;

                                            case 3: limpar_tela();
                                                    printf("Digite o modelo que deseja buscar: ");
                                                    fgets(modelo, T_STR, stdin);
                                                    formatar_maiuscula(modelo);
                                                    retirar_enter(modelo);
                                                    listar_viaturas_modelo(lista_viaturas.primeiro, modelo);
                                                    mostrar_mensagem("Pressione ENTER para continuar");
                                                    break;

                                            case 4: limpar_tela();
                                                    printf("Digite o código da viatura que deseja buscar: ");
                                                    scanf("%u", &codigo);
                                                    getchar();
                                                    viatura = listar_viatura_codigo_recursiva(lista_viaturas.primeiro, codigo);
                                                    if(viatura != NULL){
                                                        mostrar_dados_viatura(viatura->viatura, stdout);
                                                    }
                                                    else{
                                                        printf("\nERRO: não foi possível localizar a viatura de código #%u no sistema.\n", codigo);
                                                    }
                                                    mostrar_mensagem("Pressione ENTER para continuar");
                                                    break;

                                            case 5: do{
                                                        limpar_tela();
                                                        opc_exportar_viaturas = submenu_exportacao_viaturas();

                                                        switch(opc_exportar_viaturas){
                                                                case 1: limpar_tela();
                                                                        printf("Digite o nome do arquivo TXT: ");
                                                                        fgets(nome_arq, T_STR, stdin);
                                                                        retirar_enter(nome_arq);
                                                                        strcpy(destino_arq, PASTA_RELATORIOS);
                                                                        strcat(destino_arq, nome_arq);
                                                                        exportar_dados_viatura_txt(lista_viaturas.primeiro, destino_arq);
                                                                        mostrar_mensagem("Pressione ENTER para continuar");
                                                                        break;

                                                                case 2: limpar_tela();
                                                                        printf("Digite o nome do arquivo CSV: ");
                                                                        fgets(nome_arq, T_STR, stdin);
                                                                        retirar_enter(nome_arq);
                                                                        strcpy(destino_arq, PASTA_RELATORIOS);
                                                                        strcat(destino_arq, nome_arq);
                                                                        exportar_dados_viatura_csv(lista_viaturas.primeiro, destino_arq);
                                                                        mostrar_mensagem("Pressione ENTER para continuar");
                                                                        break;

                                                                case 3: limpar_tela();
                                                                        printf("Digite o nome do arquivo HTML: ");
                                                                        fgets(nome_arq, T_STR, stdin);
                                                                        retirar_enter(nome_arq);
                                                                        strcpy(destino_arq, PASTA_RELATORIOS);
                                                                        strcat(destino_arq, nome_arq);
                                                                        exportar_dados_viatura_html(lista_viaturas.primeiro, destino_arq);
                                                                        mostrar_mensagem("Pressione ENTER para continuar");
                                                                        break;

                                                                case 0: break;

                                                                default: printf("\nERRO: Opção inválida!\n");
                                                                getchar();
                                                                break;
                                                        }
                                                    } while(opc_exportar_viaturas != 0);
                                                    break;

                                            case 0: break;

                                            default: printf("\nERRO: Opção inválida!\n");
                                                    getchar();
                                                    break;
                                        }
                                    } while(opc_submenu_frota != 0);
                                    break;

                            case 3: limpar_tela();
                                    printf("Digite o código da viatura que deseja baixar: ");
                                    scanf("%u", &codigo);
                                    getchar();
                                    alterar_status_viatura(&lista_viaturas, codigo);
                                    mostrar_mensagem("Pressione ENTER para continuar");
                                    break;

                            case 4: limpar_tela();
                                    printf("Digite o código da viatura que deseja excluir: ");
                                    scanf("%u", &codigo);
                                    getchar();
                                    excluir_item_viatura(&lista_viaturas, &lista_ocorrencias, codigo);
                                    mostrar_mensagem("Pressione ENTER para continuar");
                                    break;

                            case 0: break;

                            default: printf("\nERRO: Opção inválida!\n");
                                    getchar();
                                    break;
                        }
                    } while(opc_menu_frota != 0);
                    break;

            case 2: do{
                        limpar_tela();
                        opc_menu_ocorrencia = menu_ocorrencias();

                        switch(opc_menu_ocorrencia){
                            case 1: limpar_tela();
                                    inserir_no_lista_ocorrencia(&lista_ocorrencias, criar_novo_no_ocorrencia(criar_nova_ocorrencia(&lista_ocorrencias)));
                                    break;

                            case 2: do{
                                        limpar_tela();
                                        opc_submenu_ocorrencia = submenu_consulta_ocorrencias();

                                        switch(opc_submenu_ocorrencia){
                                            case 1: limpar_tela();
                                                    listar_ocorrencias(lista_ocorrencias.primeiro);
                                                    mostrar_mensagem("Pressione ENTER para continuar");
                                                    break;

                                            case 2: limpar_tela();
                                                    listar_ocorrencias_atendidas(lista_ocorrencias.primeiro);
                                                    mostrar_mensagem("Pressione ENTER para continuar");
                                                    break;

                                            case 3: limpar_tela();
                                                    listar_ocorrencias_pendentes(lista_ocorrencias.primeiro);
                                                    mostrar_mensagem("Pressione ENTER para continuar");
                                                    break;

                                            case 4: limpar_tela();
                                                    printf("Digite o crime que deseja buscar: ");
                                                    fgets(crime, T_STR, stdin);
                                                    formatar_maiuscula(crime);
                                                    retirar_enter(crime);
                                                    listar_ocorrencias_crime(lista_ocorrencias.primeiro, crime);
                                                    mostrar_mensagem("Pressione ENTER para continuar");
                                                    break;

                                            case 5: limpar_tela();
                                                    printf("Digite o código da ocorrência que deseja buscar: ");
                                                    scanf("%u", &codigo);
                                                    getchar();
                                                    ocorrencia = listar_ocorrencia_codigo_recursiva(lista_ocorrencias.primeiro, codigo);
                                                    if(ocorrencia != NULL){
                                                        mostrar_dados_ocorrencia(ocorrencia->ocorrencia, stdout);
                                                    }
                                                    else{
                                                        printf("\nERRO: não foi possível localizar a ocorrência de código #%u no sistema.\n", codigo);
                                                    }
                                                    mostrar_mensagem("Pressione ENTER para continuar");
                                                    break;

                                            case 6: do{
                                                        limpar_tela();
                                                        opc_exportar_ocorrencias = submenu_exportacao_ocorrencias();

                                                        switch(opc_exportar_ocorrencias){
                                                                case 1: limpar_tela();
                                                                        printf("Digite o nome do arquivo TXT: ");
                                                                        fgets(nome_arq, T_STR, stdin);
                                                                        retirar_enter(nome_arq);
                                                                        strcpy(destino_arq, PASTA_RELATORIOS);
                                                                        strcat(destino_arq, nome_arq);
                                                                        exportar_dados_ocorrencia_txt(lista_ocorrencias.primeiro, destino_arq);
                                                                        mostrar_mensagem("Pressione ENTER para continuar");
                                                                        break;

                                                                case 2: limpar_tela();
                                                                        printf("Digite o nome do arquivo CSV: ");
                                                                        fgets(nome_arq, T_STR, stdin);
                                                                        retirar_enter(nome_arq);
                                                                        strcpy(destino_arq, PASTA_RELATORIOS);
                                                                        strcat(destino_arq, nome_arq);
                                                                        exportar_dados_ocorrencia_csv(lista_ocorrencias.primeiro, destino_arq);
                                                                        mostrar_mensagem("Pressione ENTER para continuar");
                                                                        break;

                                                                case 3: limpar_tela();
                                                                        printf("Digite o nome do arquivo HTML: ");
                                                                        fgets(nome_arq, T_STR, stdin);
                                                                        retirar_enter(nome_arq);
                                                                        strcpy(destino_arq, PASTA_RELATORIOS);
                                                                        strcat(destino_arq, nome_arq);
                                                                        exportar_dados_ocorrencia_html(lista_ocorrencias.primeiro, destino_arq);
                                                                        mostrar_mensagem("Pressione ENTER para continuar");
                                                                        break;

                                                                case 0: break;

                                                                default: printf("\nERRO: Opção inválida!\n");
                                                                getchar();
                                                                break;
                                                        }
                                                    } while(opc_exportar_ocorrencias != 0);
                                                    break;

                                            case 0: break;

                                            default: printf("\nERRO: Opção inválida!\n");
                                                    getchar();
                                                    break;
                                        }
                                    } while(opc_submenu_ocorrencia != 0);
                                    break;

                            case 3: limpar_tela();
                                    printf("Digite o código da ocorrência que deseja excluir: ");
                                    scanf("%u", &codigo);
                                    getchar();
                                    excluir_item_ocorrencia(&lista_ocorrencias, codigo);
                                    mostrar_mensagem("Pressione ENTER para continuar");
                                    break;

                            case 0: break;

                            default: printf("\nERRO: Opção inválida!\n");
                                    getchar();
                                    break;
                        }
                    } while(opc_menu_ocorrencia != 0);
                    break;

            case 3: do{
                        limpar_tela();
                        opc_menu_atendimento = menu_atendimento();

                        switch(opc_menu_atendimento){
                            case 1: limpar_tela();
                                    printf("Digite o código da ocorrência para iniciar o atendimento: ");
                                    scanf("%u", &codigo);
                                    getchar();
                                    realizar_atendimento(&lista_ocorrencias, &lista_viaturas, codigo);
                                    mostrar_mensagem("Pressione ENTER para continuar");
                                    break;

                            case 2: do{
                                        limpar_tela();
                                        opc_submenu_atendimento = submenu_consulta_atendimento();

                                        switch(opc_submenu_atendimento){
                                            case 1: limpar_tela();
                                                    printf("Digite a viatura que deseja buscar: ");
                                                    scanf("%u", &codigo);
                                                    getchar();
                                                    listar_ocorrencias_atendidas_viatura(lista_ocorrencias.primeiro, codigo);
                                                    mostrar_mensagem("Pressione ENTER para continuar");
                                                    break;

                                            case 2: limpar_tela();
                                                    printf("Digite o crime que deseja buscar: ");
                                                    fgets(crime, T_STR, stdin);
                                                    formatar_maiuscula(crime);
                                                    retirar_enter(crime);
                                                    listar_ocorrencias_atendidas_crime(lista_ocorrencias.primeiro, crime);
                                                    mostrar_mensagem("Pressione ENTER para continuar");
                                                    break;
                                                    
                                            case 3: limpar_tela();
                                                    printf("Digite a data incial do intervalo de busca: ");
                                                    scanf("%u/%u/%u", &data_inicial.dia, &data_inicial.mes, &data_inicial.ano);
                                                    printf("\nDigite a data final do intervalo de busca: ");
                                                    scanf("%u/%u/%u", &data_final.dia, &data_final.mes, &data_final.ano);
                                                    getchar();
                                                    listar_ocorrencias_atendidas_data(lista_ocorrencias.primeiro, data_inicial, data_final);
                                                    mostrar_mensagem("Pressione ENTER para continuar");
                                                    break;

                                            case 4: do{
                                                        limpar_tela();
                                                        opc_exportar_atendimentos = submenu_exportacao_atendimentos();

                                                        switch(opc_exportar_atendimentos){
                                                                case 1: limpar_tela();
                                                                        printf("Digite o nome do arquivo TXT: ");
                                                                        fgets(nome_arq, T_STR, stdin);
                                                                        retirar_enter(nome_arq);
                                                                        strcpy(destino_arq, PASTA_RELATORIOS);
                                                                        strcat(destino_arq, nome_arq);
                                                                        exportar_dados_atendimentos_txt(lista_ocorrencias.primeiro, destino_arq);
                                                                        mostrar_mensagem("Pressione ENTER para continuar");
                                                                        break;

                                                                case 2: limpar_tela();
                                                                        printf("Digite o nome do arquivo CSV: ");
                                                                        fgets(nome_arq, T_STR, stdin);
                                                                        retirar_enter(nome_arq);
                                                                        strcpy(destino_arq, PASTA_RELATORIOS);
                                                                        strcat(destino_arq, nome_arq);
                                                                        exportar_dados_atendimentos_csv(lista_ocorrencias.primeiro, destino_arq);
                                                                        mostrar_mensagem("Pressione ENTER para continuar");
                                                                        break;

                                                                case 3: limpar_tela();
                                                                        printf("Digite o nome do arquivo HTML: ");
                                                                        fgets(nome_arq, T_STR, stdin);
                                                                        retirar_enter(nome_arq);
                                                                        strcpy(destino_arq, PASTA_RELATORIOS);
                                                                        strcat(destino_arq, nome_arq);
                                                                        exportar_dados_atendimentos_html(lista_ocorrencias.primeiro, destino_arq);
                                                                        mostrar_mensagem("Pressione ENTER para continuar");
                                                                        break;

                                                                case 0: break;

                                                                default: printf("\nERRO: Opção inválida!\n");
                                                                getchar();
                                                                break;
                                                        }
                                                    } while(opc_exportar_atendimentos != 0);
                                                    break;

                                            case 0: break;
                                            
                                            default: printf("\nERRO: Opção inválida!\n");
                                            getchar();
                                            break;
                                        }
                                    } while(opc_submenu_atendimento != 0);
                                    break;

                            case 3: limpar_tela();
                                    printf("Digite o código da ocorrência que deseja buscar: ");
                                    scanf("%u", &codigo);
                                    getchar();
                                    cancelar_item_atendimento(&lista_ocorrencias, &lista_viaturas, codigo);
                                    mostrar_mensagem("Pressione ENTER para continuar");
                                    break;

                            case 0: break;
                            default: printf("\nERRO: Opção inválida!\n");
                                    getchar();
                                    break;
                        }
                    } while(opc_menu_atendimento != 0);
                    break;

                    case 0: break;

                    default: printf("\nERRO: Opção inválida!\n");
                            getchar();
                            break;
        }
    } while(opc_menu_principal != 0);

    // Salvar dados nos arquivos binários (falta testar)
    salvar_dados_viatura(lista_viaturas.primeiro);
    salvar_dados_ocorrencia(lista_ocorrencias.primeiro);

    return 0;
}
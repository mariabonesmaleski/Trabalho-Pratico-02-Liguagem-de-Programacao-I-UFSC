    #include "../include/listas.h"
    #include "../include/confg.h"
    #include "../include/utils.h"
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
        printf("Código.....................: %i\n", viatura.cod_viatura); 
        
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
        scanf("%i", &viatura.ano_fabricacao);

        printf("Valor......................: ");
        scanf("%f", &viatura.valor_viatura);
        getchar();
        
        strcpy(viatura.status, STATUS_ATIVO);
        printf("Status.....................: %s\n", viatura.status);

        return viatura;
    }

    ocorrencia_t criar_nova_ocorrencia(controle_lista_ocorrencias_t *codigo) //falta testar se atribuição automatica esta funcionando
    {
        ocorrencia_t ocorrencia;
        
        ocorrencia.cod_ocorrencia = encontrar_maior_cod_ocorrencias(codigo)+1;
        printf("Código.....................: %i\n", ocorrencia.cod_ocorrencia); 
        
        printf("Crime......................: ");
        fgets(ocorrencia.tipo_ocorrencia, T_STR, stdin);
        formatar_maiuscula(ocorrencia.tipo_ocorrencia);
        retirar_enter(ocorrencia.tipo_ocorrencia);

        printf("Data da ocorrẽncia.........: ");
        scanf("%i/%i/%i", &ocorrencia.data_ocorrencia.dia, &ocorrencia.data_ocorrencia.mes, &ocorrencia.data_ocorrencia.ano);
        getchar();

        printf("Nome.......................: ");
        fgets(ocorrencia.nome_ocorrencia, T_STR, stdin);
        formatar_maiuscula(ocorrencia.nome_ocorrencia);
        retirar_enter(ocorrencia.nome_ocorrencia);

        printf("Viatura vinculada..........: ");
        ocorrencia.cod_viatura_ocorrencia = 0; //ainda não possui viatura vinculada

        strcpy(ocorrencia.status_ocorrencia, STATUS_PENDENTE);
        printf("Status.....................: %s\n", ocorrencia.status_ocorrencia);
        
        return ocorrencia;
    }

    // Criar novo nó
    no_viatura_t *criar_novo_no_viatura(viatura_t viatura)
    {
        no_viatura_t *novo_no;

        novo_no = malloc(sizeof(no_viatura_t));

        novo_no->viatura = viatura;
        novo_no->prox = NULL;

        return novo_no;
    }

    no_ocorrencia_t *criar_novo_no_ocorrencia(ocorrencia_t ocorrencia)
    {
        no_ocorrencia_t *novo_no;

        novo_no = malloc(sizeof(no_ocorrencia_t));

        novo_no->ocorrencia = ocorrencia;
        novo_no->prox = NULL;

        return novo_no;
    }

    // Inserir nó na lista
    void inserir_no_lista_viatura(controle_lista_viaturas_t *controle, no_viatura_t *no_viatura)
    {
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
        if(!controle->primeiro && !controle->ultimo){
            controle->primeiro = controle->ultimo = no_ocorrencia;
        }
        else{
            controle->ultimo->prox = no_ocorrencia;
            controle->ultimo = no_ocorrencia;
        }
    }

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
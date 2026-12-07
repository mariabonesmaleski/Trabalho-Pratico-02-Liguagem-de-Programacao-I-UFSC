#include "../include/arquivos.h"
#include "../include/confg.h"
#include "../include/listas.h"
#include <stdio.h>

// Salvar dados
void salvar_dados_viatura(no_viatura_t *viatura)
{
    FILE *fp = NULL;

    fp = fopen(ARQ_VIATURA, "wb");

    if(!fp) return;

    while(viatura != NULL){
        fwrite(&viatura->viatura, sizeof(viatura_t), 1, fp);
        viatura = viatura->prox;
    }

    fclose(fp);
}

void salvar_dados_ocorrencia(no_ocorrencia_t *ocorrencia)
{
    FILE *fp = NULL;

    fp = fopen(ARQ_OCORRENCIA, "wb");

    if(!fp) return;

    while(ocorrencia != NULL){
        fwrite(&ocorrencia->ocorrencia, sizeof(ocorrencia_t), 1, fp);
        ocorrencia = ocorrencia->prox;
    }

    fclose(fp);
}


// Ler dados

void ler_dados_viatura(controle_lista_viaturas_t *controle)
{
    FILE *fp = NULL;

    fp = fopen(ARQ_VIATURA, "rb");

    viatura_t nova_viatura;
    no_viatura_t *novo_no_viatura = NULL;

    if(!fp) return;

    while(!feof(fp)){
        fread(&nova_viatura, sizeof(viatura_t), 1, fp);
            if(!feof(fp)){
                novo_no_viatura = criar_novo_no_viatura(nova_viatura);
                inserir_no_lista_viatura(controle, novo_no_viatura);
            }
    }

    fclose(fp);
}

void ler_dados_ocorrencia(controle_lista_ocorrencias_t *controle)
{
    FILE *fp = NULL;

    fp = fopen(ARQ_OCORRENCIA, "rb");

    ocorrencia_t nova_ocorrencia;
    no_ocorrencia_t *novo_no_ocorrencia = NULL;

    if(!fp) return;

    while(!feof(fp)){
        fread(&nova_ocorrencia, sizeof(ocorrencia_t), 1, fp);
            if(!feof(fp)){
                novo_no_ocorrencia = criar_novo_no_ocorrencia(nova_ocorrencia);
                inserir_no_lista_ocorrencia(controle, novo_no_ocorrencia);
            }
    }

    fclose(fp);
}

// Exportar dados
void exportar_dados_viatura_txt(no_viatura_t *viatura)
{

}

void exportar_dados_viatura_csv(no_viatura_t *viatura)
{

}

void exportar_dados_viatura_html(no_viatura_t *viatura)
{

}

void exportar_dados_ocorrencia_txt(no_ocorrencia_t *ocorrencia)
{

}

void exportar_dados_ocorrencia_csv(no_ocorrencia_t *ocorrencia)
{

}

void exportar_dados_ocorrencia_html(no_ocorrencia_t *ocorrencia)
{

}



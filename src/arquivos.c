#include "../include/arquivos.h"
#include "../include/confg.h"
#include "../include/listas.h"
#include "../include/relatorios.h"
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
void exportar_dados_viatura_txt(no_viatura_t *viatura, string nome_arq) //falta testar, pesquisar como salvar em uma pasta especifica mesmo solicitando o nome aao usuario, colocar mensagens de aviso
{
    FILE *fp = NULL;
    int controle = 0;

    fp = fopen(nome_arq, "w");

    if(!fp){
        printf("\nERRO: não foi possível exportar o arquivo!\n");
        return;
    }

    while(viatura != NULL){
        controle = 1;
        fprintf(fp, "Código.....................: %u\n", viatura->viatura.cod_viatura);
        fprintf(fp, "Tipo.......................: %s\n", viatura->viatura.tipo_viatura);
        fprintf(fp, "Fabricante.................: %s\n", viatura->viatura.fabricante);
        fprintf(fp, "Modelo.....................: %s\n", viatura->viatura.modelo);
        fprintf(fp, "Ano de fabricação..........: %u\n", viatura->viatura.ano_fabricacao);
        fprintf(fp, "Valor......................: %.2f\n", viatura->viatura.valor_viatura);
        fprintf(fp, "Status.....................: %s\n\n", viatura->viatura.status);
        viatura = viatura->prox;
    }

    fclose(fp);

    if(controle == 1){
        printf("\nArquivo exportado com sucesso!\n");
    }
    else{
        printf("\nNão existem viaturas para exportar!\n");
    }
    
}

void exportar_dados_viatura_csv(no_viatura_t *viatura, string nome_arq) //falta testar
{
    FILE *fp = NULL;
    int controle = 0;

    fp = fopen(nome_arq, "w");

    if(!fp){
        printf("\nERRO: não foi possível exportar o arquivo!\n");
        return;
    } 

    fprintf(fp, "Código; Tipo; Fabricante; Modelo; Ano de Fabricação; Valor; Status\n");

    while(viatura != NULL){
        controle = 1;
        fprintf(fp,"%u;", viatura->viatura.cod_viatura);
        fprintf(fp,"%s;", viatura->viatura.tipo_viatura);
        fprintf(fp,"%s;", viatura->viatura.fabricante);
        fprintf(fp,"%s;", viatura->viatura.modelo);
        fprintf(fp,"%u;", viatura->viatura.ano_fabricacao);
        fprintf(fp,"%.2f;", viatura->viatura.valor_viatura);
        fprintf(fp,"%s\n", viatura->viatura.status);
        viatura = viatura->prox;
    }

    fclose(fp);

    if(controle == 1){
        printf("\nArquivo exportado com sucesso!\n");
    }
    else{
        printf("\nNão existem viaturas para exportar!\n");
    }

}

void exportar_dados_viatura_html(no_viatura_t *viatura, string nome_arq) //falta testar
{
    FILE *fp = NULL;
    int controle = 0;

    fp = fopen(nome_arq, "w");

    if(!fp){
        printf("\nERRO: não foi possível exportar o arquivo!\n");
        return;
    } 

    fprintf(fp, "<html>\n");
    fprintf(fp, "<head><meta charset=\"UTF-8\"></head>\n");
    fprintf(fp, "<body>\n");
    fprintf(fp, "<table border=\"1\">\n");

    fprintf(fp, "<thead>\n");
    fprintf(fp, "<tr>");
    fprintf(fp, "<th>Código</th>");
    fprintf(fp, "<th>Tipo</th>");
    fprintf(fp, "<th>Fabricante</th>");
    fprintf(fp, "<th>Modelo</th>");
    fprintf(fp, "<th>Ano de fabricação</th>");
    fprintf(fp, "<th>Valor</th>");
    fprintf(fp, "<th>Status</th>");
    fprintf(fp, "</tr>\n");
    fprintf(fp, "</thead>\n");

    fprintf(fp, "<tbody>\n");

    while(viatura != NULL){
        controle = 1;
        fprintf(fp, "<tr>");

        fprintf(fp, "<td>%u</td>", viatura->viatura.cod_viatura);
        fprintf(fp, "<td>%s</td>", viatura->viatura.tipo_viatura);
        fprintf(fp, "<td>%s</td>", viatura->viatura.fabricante);
        fprintf(fp, "<td>%s</td>", viatura->viatura.modelo);
        fprintf(fp, "<td>%u</td>", viatura->viatura.ano_fabricacao);
        fprintf(fp, "<td>%.2f</td>", viatura->viatura.valor_viatura);
        fprintf(fp, "<td>%s</td>", viatura->viatura.status);

        fprintf(fp, "</tr>\n");

        viatura = viatura->prox;
    }

    fprintf(fp, "</tbody>\n");
    fprintf(fp, "</table>\n");
    fprintf(fp, "</body>\n");
    fprintf(fp, "</html>\n");

    fclose(fp);

    if(controle == 1){
        printf("\nArquivo exportado com sucesso!\n");
    }
    else{
        printf("\nNão existem viaturas para exportar!\n");
    }

}

void exportar_dados_ocorrencia_txt(no_ocorrencia_t *ocorrencia, string nome_arq) //falta testar
{
    FILE *fp = NULL;
    int controle = 0;

    fp = fopen(nome_arq, "w");

    if(!fp){
        printf("\nERRO: não foi possível exportar o arquivo!\n");
        return;
    } 

    while(ocorrencia != NULL){
        controle = 1;
        fprintf(fp, "Código.....................: %u\n", ocorrencia->ocorrencia.cod_ocorrencia);
        fprintf(fp, "Crime......................: %s\n", ocorrencia->ocorrencia.tipo_ocorrencia);
        fprintf(fp, "Data da ocorrência.........: %u/%u/%u\n", ocorrencia->ocorrencia.data_ocorrencia.dia, ocorrencia->ocorrencia.data_ocorrencia.mes, ocorrencia->ocorrencia.data_ocorrencia.ano);
        fprintf(fp, "Nome.......................: %s\n", ocorrencia->ocorrencia.nome_ocorrencia);
        if(ocorrencia->ocorrencia.cod_viatura_ocorrencia == 0){
            fprintf(fp, "Viatura vinculada..........: AINDA NÃO HÁ VIATURA VINCULADA\n");
        }
        else{
            fprintf(fp, "Viatura vinculada..........: %u\n", ocorrencia->ocorrencia.cod_viatura_ocorrencia);
        }
        fprintf(fp, "Status.....................: %s\n\n", ocorrencia->ocorrencia.status_ocorrencia);
        ocorrencia = ocorrencia->prox;
    }

    fclose(fp);

    if(controle == 1){
        printf("\nArquivo exportado com sucesso!\n");
    }
    else{
        printf("\nNão existem ocorrências para exportar!\n");
    }

}

void exportar_dados_ocorrencia_csv(no_ocorrencia_t *ocorrencia, string nome_arq) //falta testar
{
    FILE *fp = NULL;
    int controle = 0;

    fp = fopen(nome_arq, "w");

    if(!fp){
        printf("\nERRO: não foi possível exportar o arquivo!\n");
        return;
    } 

    fprintf(fp, "Código; Tipo; Data Ocorrência; Nome; Viatura Vinculada; Status\n");

    while(ocorrencia != NULL){
        controle = 1;
        fprintf(fp, "%u;", ocorrencia->ocorrencia.cod_ocorrencia);
        fprintf(fp, "%s;", ocorrencia->ocorrencia.tipo_ocorrencia);
        fprintf(fp, "%u/%u/%u;", ocorrencia->ocorrencia.data_ocorrencia.dia, ocorrencia->ocorrencia.data_ocorrencia.mes, ocorrencia->ocorrencia.data_ocorrencia.ano);
        fprintf(fp, "%s;", ocorrencia->ocorrencia.nome_ocorrencia);
        if(ocorrencia->ocorrencia.cod_viatura_ocorrencia == 0){
            fprintf(fp, "AINDA NÃO HÁ VIATURA VINCULADA;");
        }
        else{
            fprintf(fp, "%u;", ocorrencia->ocorrencia.cod_viatura_ocorrencia);
        }
        fprintf(fp, "%s\n", ocorrencia->ocorrencia.status_ocorrencia);

        ocorrencia = ocorrencia->prox;
    }
    
    fclose(fp);

    if(controle == 1){
        printf("\nArquivo exportado com sucesso!\n");
    }
    else{
        printf("\nNão existem ocorrencias para exportar!\n");
    }

}

void exportar_dados_ocorrencia_html(no_ocorrencia_t *ocorrencia, string nome_arq) //falta testar
{
    FILE *fp = NULL;
    int controle = 0;

    fp = fopen(nome_arq, "w");

    if(!fp){
        printf("\nERRO: não foi possível exportar o arquivo!\n");
        return;
    } 

    fprintf(fp, "<html>\n");
    fprintf(fp, "<head><meta charset=\"UTF-8\"></head>\n");
    fprintf(fp, "<body>\n");
    fprintf(fp, "<table border=\"1\">\n");

    fprintf(fp, "<thead>\n");
    fprintf(fp, "<tr>");
    fprintf(fp, "<th>Código</th>");
    fprintf(fp, "<th>Tipo</th>");
    fprintf(fp, "<th>Data Ocorrência</th>");
    fprintf(fp, "<th>Nome</th>");
    fprintf(fp, "<th>Viatura Vinculada</th>");
    fprintf(fp, "<th>Status</th>");
    fprintf(fp, "</tr>\n");
    fprintf(fp, "</thead>\n");

    fprintf(fp, "<tbody>\n");

    while(ocorrencia != NULL){
        controle = 1;
        fprintf(fp, "<tr>");

        fprintf(fp, "<td>%u</td>", ocorrencia->ocorrencia.cod_ocorrencia);
        fprintf(fp, "<td>%s</td>", ocorrencia->ocorrencia.tipo_ocorrencia);
        fprintf(fp, "<td>%u/%u/%u</td>", ocorrencia->ocorrencia.data_ocorrencia.dia, ocorrencia->ocorrencia.data_ocorrencia.mes, ocorrencia->ocorrencia.data_ocorrencia.ano);
        fprintf(fp, "<td>%s</td>", ocorrencia->ocorrencia.nome_ocorrencia);
        if(ocorrencia->ocorrencia.cod_viatura_ocorrencia == 0){
            fprintf(fp, "<td>AINDA NÃO HÁ VIATURA VINCULADA</td>");
        }
        else{
            fprintf(fp, "<td>%u</td>", ocorrencia->ocorrencia.cod_viatura_ocorrencia);
        }
        fprintf(fp, "<td>%s</td>", ocorrencia->ocorrencia.status_ocorrencia);

        fprintf(fp, "</tr>\n");

        ocorrencia = ocorrencia->prox;
    }

    fprintf(fp, "</tbody>\n");
    fprintf(fp, "</table>\n");
    fprintf(fp, "</body>\n");
    fprintf(fp, "</html>\n");

    fclose(fp);

    if(controle == 1){
        printf("\nArquivo exportado com sucesso!\n");
    }
    else{
        printf("\nNão existem ocorrências para exportar!\n");
    }

}

void exportar_dados_atendimentos_txt(no_ocorrencia_t *ocorrencia, string nome_arq)
{
    FILE *fp = NULL;
    int controle = 0;

    fp = fopen(nome_arq, "w");

    if(!fp){
        printf("\nERRO: não foi possível exportar o arquivo!\n");
        return;
    } 

    while(ocorrencia != NULL){
        controle = 1;
        if(strcmp(ocorrencia->ocorrencia.status_ocorrencia, STATUS_ATENDIDO)== 0){
            fprintf(fp, "Código.....................: %u\n", ocorrencia->ocorrencia.cod_ocorrencia);
            fprintf(fp, "Crime......................: %s\n", ocorrencia->ocorrencia.tipo_ocorrencia);
            fprintf(fp, "Data da ocorrência.........: %u/%u/%u\n", ocorrencia->ocorrencia.data_ocorrencia.dia, ocorrencia->ocorrencia.data_ocorrencia.mes, ocorrencia->ocorrencia.data_ocorrencia.ano);
            fprintf(fp, "Nome.......................: %s\n", ocorrencia->ocorrencia.nome_ocorrencia);
            if(ocorrencia->ocorrencia.cod_viatura_ocorrencia == 0){
                fprintf(fp, "Viatura vinculada..........: AINDA NÃO HÁ VIATURA VINCULADA\n");
            }
            else{
                fprintf(fp, "Viatura vinculada..........: %u\n", ocorrencia->ocorrencia.cod_viatura_ocorrencia);
            }
            fprintf(fp, "Status.....................: %s\n\n", ocorrencia->ocorrencia.status_ocorrencia);
        }
        ocorrencia = ocorrencia->prox;
    }

    fclose(fp);

    if(controle == 1){
        printf("\nArquivo exportado com sucesso!\n");
    }
    else{
        printf("\nNão existem atendimentos para exportar!\n");
    }

}

void exportar_dados_atendimentos_csv(no_ocorrencia_t *ocorrencia, string nome_arq)
{
    FILE *fp = NULL;
    int controle = 0;

    fp = fopen(nome_arq, "w");

    if(!fp){
        printf("\nERRO: não foi possível exportar o arquivo!\n");
        return;
    } 

    fprintf(fp, "Código; Tipo; Data Ocorrência; Nome; Viatura Vinculada; Status\n");

    while(ocorrencia != NULL){
        if(strcmp(ocorrencia->ocorrencia.status_ocorrencia, STATUS_ATENDIDO)== 0){
            controle = 1;
            fprintf(fp, "%u;", ocorrencia->ocorrencia.cod_ocorrencia);
            fprintf(fp, "%s;", ocorrencia->ocorrencia.tipo_ocorrencia);
            fprintf(fp, "%u/%u/%u;", ocorrencia->ocorrencia.data_ocorrencia.dia, ocorrencia->ocorrencia.data_ocorrencia.mes, ocorrencia->ocorrencia.data_ocorrencia.ano);
            fprintf(fp, "%s;", ocorrencia->ocorrencia.nome_ocorrencia);
            if(ocorrencia->ocorrencia.cod_viatura_ocorrencia == 0){
                fprintf(fp, "AINDA NÃO HÁ VIATURA VINCULADA;");
            }
            else{
                fprintf(fp, "%u;", ocorrencia->ocorrencia.cod_viatura_ocorrencia);
            }
            fprintf(fp, "%s\n", ocorrencia->ocorrencia.status_ocorrencia);
        }
        ocorrencia = ocorrencia->prox;
    }
    
    fclose(fp);

    if(controle == 1){
        printf("\nArquivo exportado com sucesso!\n");
    }
    else{
        printf("\nNão existem atendimentos para exportar!\n");
    }

}

void exportar_dados_atendimentos_html(no_ocorrencia_t *ocorrencia, string nome_arq)
{
    FILE *fp = NULL;
    int controle = 0;

    fp = fopen(nome_arq, "w");

    if(!fp){
        printf("\nERRO: não foi possível exportar o arquivo!\n");
        return;
    } 

    fprintf(fp, "<html>\n");
    fprintf(fp, "<head><meta charset=\"UTF-8\"></head>\n");
    fprintf(fp, "<body>\n");
    fprintf(fp, "<table border=\"1\">\n");

    fprintf(fp, "<thead>\n");
    fprintf(fp, "<tr>");
    fprintf(fp, "<th>Código</th>");
    fprintf(fp, "<th>Tipo</th>");
    fprintf(fp, "<th>Data Ocorrência</th>");
    fprintf(fp, "<th>Nome</th>");
    fprintf(fp, "<th>Viatura Vinculada</th>");
    fprintf(fp, "<th>Status</th>");
    fprintf(fp, "</tr>\n");
    fprintf(fp, "</thead>\n");

    fprintf(fp, "<tbody>\n");

    while(ocorrencia != NULL){
        if(strcmp(ocorrencia->ocorrencia.status_ocorrencia, STATUS_ATENDIDO)== 0){
            controle = 1;
            fprintf(fp, "<tr>");

            fprintf(fp, "<td>%u</td>", ocorrencia->ocorrencia.cod_ocorrencia);
            fprintf(fp, "<td>%s</td>", ocorrencia->ocorrencia.tipo_ocorrencia);
            fprintf(fp, "<td>%u/%u/%u</td>", ocorrencia->ocorrencia.data_ocorrencia.dia, ocorrencia->ocorrencia.data_ocorrencia.mes, ocorrencia->ocorrencia.data_ocorrencia.ano);
            fprintf(fp, "<td>%s</td>", ocorrencia->ocorrencia.nome_ocorrencia);
            if(ocorrencia->ocorrencia.cod_viatura_ocorrencia == 0){
                fprintf(fp, "<td>AINDA NÃO HÁ VIATURA VINCULADA</td>");
            }
            else{
                fprintf(fp, "<td>%u</td>", ocorrencia->ocorrencia.cod_viatura_ocorrencia);
            }
            fprintf(fp, "<td>%s</td>", ocorrencia->ocorrencia.status_ocorrencia);

            fprintf(fp, "</tr>\n");

        }
        ocorrencia = ocorrencia->prox;
    }

    fprintf(fp, "</tbody>\n");
    fprintf(fp, "</table>\n");
    fprintf(fp, "</body>\n");
    fprintf(fp, "</html>\n");

    fclose(fp);

    if(controle == 1){
        printf("\nArquivo exportado com sucesso!\n");
    }
    else{
        printf("\nNão existem atendimentos para exportar!\n");
    }

}




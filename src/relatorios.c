#include "../include/relatorios.h"
#include <stdio.h>

void mostrar_dados_viatura(viatura_t viatura)
{
    printf("Código.....................: %i\n", viatura.cod_viatura);
    printf("Tipo.......................: %s\n", viatura.tipo_viatura);
    printf("Fabricante.................: %s\n", viatura.fabricante);
    printf("Modelo.....................: %s\n", viatura.modelo);
    printf("Ano de fabricação..........: %i\n", viatura.ano_fabricacao);
    printf("Valor......................: %2.f\n", viatura.valor_viatura);
    printf("Status.....................: %s\n\n", viatura.status);
}

void mostrar_dados_ocorrencia(ocorrencia_t ocorrencia)
{
    printf("Código.....................: %i\n", ocorrencia.cod_ocorrencia);
    printf("Crime......................: %s\n", ocorrencia.tipo_ocorrencia);
    printf("Data da ocorrẽncia.........: %i/%i/%i\n", ocorrencia.data_ocorrencia.dia, ocorrencia.data_ocorrencia.mes, ocorrencia.data_ocorrencia.ano);
    printf("Nome.......................: %s\n", ocorrencia.nome_ocorrencia);
    printf("Viatura vinculada..........: %i\n", ocorrencia.cod_viatura_ocorrencia);
    printf("Status.....................: %s\n\n", ocorrencia.status_ocorrencia);
}
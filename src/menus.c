#include "../include/menus.h"
#include <stdio.h>

int menu_principal()
{
    int opcao;

    printf("Seja bem vindo(a)!\n");
    printf("---------------------------------------------------------\n");
    printf("MENU PRINCIPAL\n");
    printf("---------------------------------------------------------\n");
    printf("01. Gerenciar frota de viaturas.\n");
    printf("02. Gerenciar ocorrências.\n");
    printf("03. Atendimento de ocorrências.\n");
    printf("00. Sair do programa.\n");
    printf("---------------------------------------------------------\n");
    printf("\033[1;32mSelecione a opção desejada::: \033[0m");
    scanf("%i", &opcao);
    getchar();

    return opcao;
}

int menu_viaturas()
{
    int opcao;

    printf("---------------------------------------------------------\n");
    printf("MENU >>> FROTA DE VIATURAS\n");
    printf("---------------------------------------------------------\n");
    printf("01. Cadastrar nova viatura.\n");
    printf("02. Consultas e relatórios.\n");
    printf("03. Dar baixa em uma viatura.\n");
    printf("04. Excluir viatura.\n");
    printf("00. Retornar ao menu principal.\n");
    printf("---------------------------------------------------------\n");
    printf("\033[1;32mSelecione a opção desejada::: \033[0m");
    scanf("%i", &opcao);
    getchar();
    
    return opcao;

}

int menu_ocorrencias()
{
    int opcao;

    printf("---------------------------------------------------------\n");
    printf("MENU >>> OCORRÊNCIAS\n");
    printf("---------------------------------------------------------\n");
    printf("01. Cadastrar nova ocorrência.\n");
    printf("02. Consultas e relatórios.\n");
    printf("03. Excluir ocorrência.\n");
    printf("00. Retornar ao menu principal.\n");
    printf("---------------------------------------------------------\n");
    printf("\033[1;32mSelecione a opção desejada::: \033[0m");
    scanf("%i", &opcao);
    getchar();

    return opcao;
}

int menu_atendimento()
{
    int opcao;

    printf("---------------------------------------------------------\n");
    printf("MENU >>> ATENDIMENTO DE OCORRÊNCIAS\n");
    printf("---------------------------------------------------------\n");
    printf("01. Atender ocorrência pendente.\n");
    printf("02. Consultas e relatórios.\n");
    printf("03. Cancelar atendimento.\n");
    printf("00. Retornar ao menu principal.\n");
    printf("---------------------------------------------------------\n");
    printf("\033[1;32mSelecione a opção desejada::: \033[0m");
    scanf("%i", &opcao);
    getchar();

    return opcao;
}

//Submenus
int submenu_consulta_viaturas()
{
    int opcao;

    printf("---------------------------------------------------------\n");
    printf("MENU >>> FROTA DE VIATURAS >>> CONSULTAS E RELATÓRIOS\n");
    printf("---------------------------------------------------------\n");
    printf("01. Listar todas as viaturas.\n");
    printf("02. Listar viaturas ativas.\n");
    printf("03. Listar viaturas por modelo.\n");
    printf("04. Consultar viatura por código.\n");
    printf("05. Exportar relatório de viaturas.\n");
    printf("00. Retornar ao menu anterior.\n");
    printf("---------------------------------------------------------\n");
    printf("\033[1;32mSelecione a opção desejada::: \033[0m");
    scanf("%i", &opcao);
    getchar();

    return opcao;
}
int submenu_consulta_ocorrencias()
{
    int opcao;

    printf("---------------------------------------------------------\n");
    printf("MENU >>> OCORRÊNCIAS >>> CONSULTAS E RELATÓRIOS\n");
    printf("---------------------------------------------------------\n");
    printf("01. Listar todas as ocorrências.\n");
    printf("02. Listar ocorrências atendidas.\n");
    printf("03. Listar ocorrências pendentes.\n");
    printf("04. Listar ocorrências por crime.\n");
    printf("05. Consultar ocorrência por código.\n");
    printf("06. Exportar relatório de ocorrências.\n");
    printf("00. Retornar ao menu anterior.\n");
    printf("---------------------------------------------------------\n");
    printf("\033[1;32mSelecione a opção desejada::: \033[0m");
    scanf("%i", &opcao);
    getchar();

    return opcao;
}

int submenu_consulta_atendimento()
{
    int opcao;

    printf("---------------------------------------------------------\n");
    printf("MENU >>> ATENDIMENTO >>> CONSULTAS E RELATÓRIOS\n");
    printf("---------------------------------------------------------\n");
    printf("01. Listar ocorrências atendidas por viatura.\n");
    printf("02. Listar ocorrências atendidas por crime.\n");
    printf("03. Listar ocorrências atendidas por período.\n");
    printf("04. Exportar relatório de atendimento.\n");
    printf("00. Retornar ao menu anterior.\n");
    printf("---------------------------------------------------------\n");
    printf("\033[1;32mSelecione a opção desejada::: \033[0m");
    scanf("%i", &opcao);
    getchar();

    return opcao;
}

int submenu_exportacao_viaturas()
{
    int opcao;

    printf("---------------------------------------------------------\n");
    printf("MENU >>> FROTA DE VIATURAS >>> CONSULTAS E RELATÓRIOS\n >>> EXPORTAÇÃO DE ARQUIVOS\n");
    printf("---------------------------------------------------------\n");
    printf("01. Exportar viaturas em formato TXT.\n");
    printf("02. Exportar viaturas em formato CSV.\n");
    printf("03. Exportar viaturas em formato HTML.\n");
    printf("00. Retornar ao menu anterior.\n");
    printf("---------------------------------------------------------\n");
    printf("\033[1;32mSelecione a opção desejada::: \033[0m");
    scanf("%i", &opcao);
    getchar();

    return opcao;
}

int submenu_exportacao_ocorrencias()
{
    int opcao;

    printf("---------------------------------------------------------\n");
    printf("MENU >>> OCORRÊNCIAS >>> CONSULTAS E RELATÓRIOS\n >>> EXPORTAÇÃO DE ARQUIVOS\n");
    printf("---------------------------------------------------------\n");
    printf("01. Exportar ocorrências em formato TXT.\n");
    printf("02. Exportar ocorrências em formato CSV.\n");
    printf("03. Exportar ocorrências em formato HTML.\n");
    printf("00. Retornar ao menu anterior.\n");
    printf("---------------------------------------------------------\n");
    printf("\033[1;32mSelecione a opção desejada::: \033[0m");
    scanf("%i", &opcao);
    getchar();

    return opcao;
}

int submenu_exportacao_atendimentos()
{
    int opcao;

    printf("---------------------------------------------------------\n");
    printf("MENU >>> ATENDIMENTO >>> CONSULTAS E RELATÓRIOS\n >>> EXPORTAÇÃO DE ARQUIVOS\n");
    printf("---------------------------------------------------------\n");
    printf("01. Exportar atendimentos em formato TXT.\n");
    printf("02. Exportar atendimentos em formato CSV.\n");
    printf("03. Exportar atendimentos em formato HTML.\n");
    printf("00. Retornar ao menu anterior.\n");
    printf("---------------------------------------------------------\n");
    printf("\033[1;32mSelecione a opção desejada::: \033[0m");
    scanf("%i", &opcao);
    getchar();

    return opcao;
}

// Menus auxiliares
int menu_cancelar_atendimento()
{
    int opcao;

    printf("---------------------------------------------------------\n");
    printf("MENU >>> ATENDIMENTO >>> CANCELAR ATENDIMENTO\n");
    printf("---------------------------------------------------------\n");
    printf("01. Alterar status para PENDENTE.\n");
    printf("02. Trocar viatura vinculada.\n");
    printf("03. Alterar status para PENDENTE e trocar viatura.\n");
    printf("00. Retornar ao menu anterior.\n");
    printf("---------------------------------------------------------\n");
    printf("\033[1;32mSelecione a opção desejada::: \033[0m");
    scanf("%i", &opcao);
    getchar();

    return opcao;   
}


    
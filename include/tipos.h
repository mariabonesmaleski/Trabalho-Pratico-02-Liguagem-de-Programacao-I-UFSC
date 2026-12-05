#ifndef TIPOS_H
#define TIPOS_H

#define T_STR 200

typedef unsigned int u_int;
typedef char string[T_STR];

typedef struct data{
    u_int dia;
    u_int mes;
    u_int ano;
} data_t;

// Dados de uma viatura:
typedef struct viatura{
    u_int cod_viatura;
    string tipo_viatura; // carro ou moto
    string fabricante;
    string modelo;
    u_int ano_fabricacao;
    float valor_viatura;
    string status; //ativo ou baixado
} viatura_t;

// Dados de uma ocorrência
typedef struct ocorrencia{
    u_int cod_ocorrencia; 
    string tipo_ocorrencia; //assalto, latrocinio, roubo, furto, acidente de transito, assassinato, etc
    data_t data_ocorrencia;
    string nome_ocorrencia;
    u_int cod_viatura_ocorrencia;    
    string status_ocorrencia; // atendida ou pendente
} ocorrencia_t;

// Criação de nós:
typedef struct no_viatura{
    viatura_t viatura;
    struct no_viatura *prox;
} no_viatura_t;

typedef struct no_ocorrencia{
    ocorrencia_t ocorrencia;
    struct no_ocorrencia *prox;
} no_ocorrencia_t;

// Controle das listas:
typedef struct controle_lista_viaturas{
    no_viatura_t *primeiro;
    no_viatura_t *ultimo;
    int proximo_cod;
} controle_lista_viaturas_t;

typedef struct controle_lista_ocorrencias{
    no_ocorrencia_t *primeiro;
    no_ocorrencia_t *ultimo;
    int proximo_cod;
} controle_lista_ocorrencias_t;

#endif
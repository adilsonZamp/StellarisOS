#ifndef MODELOS_H
#define MODELOS_H

#include <stddef.h>

#define NOME 60
#define SETOR 40
#define DESC 120

typedef struct {
    int id;
    char nome[NOME];
    int idade;
    char setor[SETOR];
    char profissao[50];
    int ativo;
} Habitante;

typedef struct {
    int id;
    char nome[40];
    float quantidade;
    float capacidade;
    float consumo_diario;
} Recurso;

typedef struct {
    int id;
    char descricao[DESC];
    char setor[SETOR];
    int responsavel_id;
    int prioridade;
    int status;
} Tarefa;

typedef struct {
    Habitante *habitantes;
    size_t qtd_habitantes;
    size_t capacidade_habitantes;

    Recurso *recursos;
    size_t qtd_recursos;
    size_t capacidade_recursos;

    Tarefa *tarefas;
    size_t qtd_tarefas;
    size_t capacidade_tarefas;

    int proximo_id_habitante;
    int proximo_id_recurso;
    int proximo_id_tarefa;
} Colonia;
#endif

#include <stdlib.h>
#include "colonia.h"

int colonia_inicializar(Colonia *c)
{
    if (!c)
        return 0;

    c->qtd_habitantes = c->qtd_recursos = c->qtd_tarefas = 0;
    c->capacidade_habitantes = c->capacidade_recursos = c->capacidade_tarefas = 4;
    c->proximo_id_habitante = c->proximo_id_recurso = c->proximo_id_tarefa = 1;

    c->habitantes = calloc(c->capacidade_habitantes, sizeof(Habitante));
    c->recursos = calloc(c->capacidade_recursos, sizeof(Recurso));
    c->tarefas = calloc(c->capacidade_tarefas, sizeof(Tarefa));

    if (!c->habitantes || !c->recursos || !c->tarefas)
    {
        colonia_liberar(c);
        return 0;
    }
    return 1;
}

void colonia_liberar(Colonia *c)
{
    if (!c)
        return;
    free(c->habitantes);
    free(c->recursos);
    free(c->tarefas);

    c->habitantes = NULL;
    c->recursos = NULL;
    c->tarefas = NULL;
    c->qtd_habitantes = c->qtd_recursos = c->qtd_tarefas = 0;
}

int reservar(void **p, size_t *cap, size_t n, size_t tam)
{
    size_t novo;
    void *tmp;
    if (n <= *cap)
        return 1;

    novo = *cap ? *cap : 4;
    while (novo < n)
        novo *= 2;

    tmp = realloc(*p, novo * tam);
    if (!tmp)
        return 0;
    *p = tmp;
    *cap = novo;
    return 1;
}

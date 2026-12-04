#include <stdio.h>
#include <string.h>
#include "tarefas.h"
#include "colonia.h"

Tarefa *buscar_tarefa(Colonia *c, int id)
{
    size_t i;
    for (i = 0; i < c->qtd_tarefas; i++)
    {
        if (c->tarefas[i].id == id)
            return &c->tarefas[i];
    }
    return NULL;
}

int inserir_tarefa(Colonia *c, const Tarefa *t)
{
    Tarefa x;
    if (!reservar((void **)&c->tarefas, &c->capacidade_tarefas, c->qtd_tarefas + 1, sizeof *t))
        return 0;

    x = *t;
    x.id = c->proximo_id_tarefa++;
    c->tarefas[c->qtd_tarefas++] = x;
    return x.id;
}

int alterar_tarefa(Colonia *c, int id, const Tarefa *t)
{
    Tarefa *x = buscar_tarefa(c, id);

    if (!x || !t)
        return 0;

    int id_original = x->id;
    *x = *t;
    x->id = id_original;
    return 1;
}

int excluir_tarefa(Colonia *c, int id)
{
    size_t i;
    for (i = 0; i < c->qtd_tarefas; i++)
    {
        if (c->tarefas[i].id == id)
        {
            memmove(&c->tarefas[i], &c->tarefas[i + 1], (c->qtd_tarefas - i - 1) * sizeof(Tarefa));
            c->qtd_tarefas--;
            return 1;
        }
    }
    return 0;
}

void listar_tarefas(const Colonia *c)
{
    size_t i;
    const char *status_nomes[] = {"PENDENTE", "ANDAMENTO", "CONCLUIDA", "CANCELADA"};
    printf("ID  DESCRICAO                                      SETOR          STATUS\n");
    for (i = 0; i < c->qtd_tarefas; i++)
    {
        const Tarefa *t = &c->tarefas[i];
        int indice_status = t->status >= 0 && t->status < 4 ? t->status : 0;
        printf("%-3d %-45s %-14s %s\n", t->id, t->descricao, t->setor, status_nomes[indice_status]);
    }
    if (!c->qtd_tarefas)
        printf("Sem tarefas.\n");
}

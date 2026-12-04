#include <stdio.h>
#include <string.h>
#include "recursos.h"
#include "colonia.h"

Recurso *buscar_recurso(Colonia *c, int id)
{
    size_t i;
    for (i = 0; i < c->qtd_recursos; i++)
    {
        if (c->recursos[i].id == id)
            return &c->recursos[i];
    }
    return NULL;
}

int inserir_recurso(Colonia *c, const Recurso *r)
{
    Recurso x;
    if (!reservar((void **)&c->recursos, &c->capacidade_recursos, c->qtd_recursos + 1, sizeof *r))
        return 0;

    x = *r;
    x.id = c->proximo_id_recurso++;
    c->recursos[c->qtd_recursos++] = x;
    return x.id;
}

int alterar_recurso(Colonia *c, int id, const Recurso *r)
{
    Recurso *x = buscar_recurso(c, id);

    if (!x || !r)
        return 0;

    int id_original = x->id;
    *x = *r;
    x->id = id_original;
    return 1;
}

int excluir_recurso(Colonia *c, int id)
{
    size_t i;
    for (i = 0; i < c->qtd_recursos; i++)
    {
        if (c->recursos[i].id == id)
        {
            memmove(&c->recursos[i], &c->recursos[i + 1], (c->qtd_recursos - i - 1) * sizeof(Recurso));
            c->qtd_recursos--;
            return 1;
        }
    }
    return 0;
}

void listar_recursos(const Colonia *c)
{
    size_t i;
    printf("ID  RECURSO              ESTOQUE   CAPACIDADE  CONSUMO/DIA\n");
    for (i = 0; i < c->qtd_recursos; i++)
    {
        const Recurso *r = &c->recursos[i];
        printf("%-3d %-20s %-9.2f %-11.2f %.2f\n", r->id, r->nome, r->quantidade, r->capacidade, r->consumo_diario);
    }
    if (!c->qtd_recursos)
        printf("Sem recursos.\n");
}

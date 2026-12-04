#include <stdio.h>
#include <string.h>
#include "habitantes.h"
#include "colonia.h"

Habitante *buscar_habitante(Colonia *c, int id)
{
    size_t i;
    for (i = 0; i < c->qtd_habitantes; i++)
    {
        if (c->habitantes[i].id == id)
            return &c->habitantes[i];
    }
    return NULL;
}

int inserir_habitante(Colonia *c, const Habitante *h)
{
    Habitante x;
    if (!reservar((void **)&c->habitantes, &c->capacidade_habitantes, c->qtd_habitantes + 1, sizeof *h))
        return 0;

    x = *h;
    x.id = c->proximo_id_habitante++;
    c->habitantes[c->qtd_habitantes++] = x;
    return x.id;
}

int alterar_habitante(Colonia *c, int id, const Habitante *h)
{
    Habitante *x = buscar_habitante(c, id);

    if (!x || !h)
        return 0;

    int id_original = x->id;
    *x = *h;
    x->id = id_original;
    return 1;
}

int excluir_habitante(Colonia *c, int id)
{
    size_t i;
    for (i = 0; i < c->qtd_habitantes; i++)
    {
        if (c->habitantes[i].id == id)
        {
            memmove(&c->habitantes[i], &c->habitantes[i + 1], (c->qtd_habitantes - i - 1) * sizeof(Habitante));
            c->qtd_habitantes--;
            return 1;
        }
    }
    return 0;
}

void listar_habitantes(const Colonia *c)
{
    size_t i;
    printf("ID  NOME                         IDADE SETOR\n");
    for (i = 0; i < c->qtd_habitantes; i++)
        printf("%-3d %-28s %-5d %s\n", c->habitantes[i].id, c->habitantes[i].nome, c->habitantes[i].idade, c->habitantes[i].setor);
    if (!c->qtd_habitantes)
        printf("Sem habitantes.\n");
}

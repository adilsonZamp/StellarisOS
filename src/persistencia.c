#include <stdio.h>
#include <stdlib.h>

#ifdef _WIN32
#include <direct.h>
#define MKDIR(p) _mkdir(p)
#else
#include <sys/stat.h>
#define MKDIR(p) mkdir(p, 0777)
#endif

#include "persistencia.h"

static int salvar(const char *p, const void *d, size_t n, size_t tam)
{
    FILE *f = fopen(p, "wb");
    int ok;

    if (!f)
        return 0;

    ok = fwrite(&n, sizeof n, 1, f) == 1;
    if (ok && n)
        ok = fwrite(d, tam, n, f) == n;
    fclose(f);
    return ok;
}

static int carregar(const char *p, void **d, size_t *n, size_t *cap, size_t tam)
{
    FILE *f = fopen(p, "rb");
    size_t q;
    void *x;

    if (!f)
        return 0;

    if (fread(&q, sizeof q, 1, f) != 1 || q > 100000)
    {
        fclose(f);
        return 0;
    }
    x = malloc((q ? q : 1) * tam);
    if (!x)
    {
        fclose(f);
        return 0;
    }

    if (q && fread(x, tam, q, f) != q)
    {
        free(x);
        fclose(f);
        return 0;
    }
    fclose(f);
    free(*d);
    *d = x;
    *n = q;
    *cap = q ? q : 1;
    return 1;
}

int persistencia_salvar(const Colonia *c)
{
    int a, b, d;

    MKDIR("data");
    a = salvar("data/habitantes.dat", c->habitantes, c->qtd_habitantes, sizeof(Habitante));
    b = salvar("data/recursos.dat", c->recursos, c->qtd_recursos, sizeof(Recurso));
    d = salvar("data/tarefas.dat", c->tarefas, c->qtd_tarefas, sizeof(Tarefa));
    return a && b && d;
}

int persistencia_carregar(Colonia *c)
{
    size_t i;

    int a = carregar("data/habitantes.dat", (void **)&c->habitantes,
                     &c->qtd_habitantes, &c->capacidade_habitantes, sizeof(Habitante));
    int b = carregar("data/recursos.dat", (void **)&c->recursos,
                     &c->qtd_recursos, &c->capacidade_recursos, sizeof(Recurso));
    int d = carregar("data/tarefas.dat", (void **)&c->tarefas,
                     &c->qtd_tarefas, &c->capacidade_tarefas, sizeof(Tarefa));
    for (i = 0; i < c->qtd_habitantes; i++)
    {
        if (c->habitantes[i].id >= c->proximo_id_habitante)
            c->proximo_id_habitante = c->habitantes[i].id + 1;
    }
    for (i = 0; i < c->qtd_recursos; i++)
    {
        if (c->recursos[i].id >= c->proximo_id_recurso)
            c->proximo_id_recurso = c->recursos[i].id + 1;
    }
    for (i = 0; i < c->qtd_tarefas; i++)
    {
        if (c->tarefas[i].id >= c->proximo_id_tarefa)
            c->proximo_id_tarefa = c->tarefas[i].id + 1;
    }
    return a || b || d;
}

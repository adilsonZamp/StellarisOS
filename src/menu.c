#include <stdio.h>
#include "menu.h"
#include "interface.h"
#include "habitantes.h"
#include "recursos.h"
#include "tarefas.h"
#include "persistencia.h"

static void painel(const Colonia *c)
{
    size_t i;

    tela("MISSION CONTROL");
    printf("Habitantes: %zu | Recursos: %zu | Tarefas: %zu\n",
           c->qtd_habitantes, c->qtd_recursos, c->qtd_tarefas);
    printf("AUTONOMIA DOS ESTOQUES\n");
    for (i = 0; i < c->qtd_recursos; i++)
    {
        const Recurso *r = &c->recursos[i];
        if (r->consumo_diario > 0)
            printf("%-20s %.1f dias\n", r->nome, r->quantidade / r->consumo_diario);
        else
            printf("%-20s consumo nao informado\n", r->nome);
        if (r->capacidade > 0 && r->quantidade <= r->capacidade * .2f)
            printf(" ALERTA: estoque baixo de %s\n", r->nome);
    }
}

void menu_principal(Colonia *c)
{
    int op;

    do
    {
        tela("CENTRAL DE CONTROLE DA COLONIA");
        printf("1 Painel operacional\n2 Habitantes\n3 Recursos\n4 Tarefas\n5 Salvar agora\n0 Encerrar\n");
        op = inteiro("Comando: ");
        switch (op)
        {
        case 1:
            painel(c);
            pausa();
            break;
        case 2:
            menu_habitantes(c);
            break;
        case 3:
            menu_recursos(c);
            break;
        case 4:
            menu_tarefas(c);
            break;
        case 5:
            printf("%s\n", persistencia_salvar(c) ? "Dados salvos." : "Falha ao salvar.");
            pausa();
            break;
        case 0:
            break;
        default:
            printf("Opcao invalida.\n");
            pausa();
        }
    } while (op);
}

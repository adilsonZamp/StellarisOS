#include <stdio.h>
#include "recursos.h"
#include "interface.h"

static Recurso ler(void)
{
    Recurso r = {0};

    texto("Nome: ", r.nome, sizeof r.nome);
    r.quantidade = decimal("Estoque: ");
    r.capacidade = decimal("Capacidade: ");
    r.consumo_diario = decimal("Consumo diario: ");
    return r;
}

void menu_recursos(Colonia *c)
{
    int op, id;
    Recurso r;
    Recurso *p;

    do
    {
        tela("RESOURCE MONITOR");
        printf("1 Cadastrar  2 Listar  3 Consultar  4 Alterar  5 Excluir  0 Voltar\n");
        op = inteiro("Opcao: ");
        switch (op)
        {
        case 1:
            r = ler();
            printf("ID gerado: %d\n", inserir_recurso(c, &r));
            break;
        case 2:
            listar_recursos(c);
            break;
        case 3:
            id = inteiro("ID: ");
            p = buscar_recurso(c, id);
            if (p)
                printf("%s: %.2f / %.2f\n", p->nome, p->quantidade, p->capacidade);
            else
                printf("Nao encontrado.\n");
            break;
        case 4:
            id = inteiro("ID: ");
            r = ler();
            printf("%s\n", alterar_recurso(c, id, &r) ? "Alterado." : "Nao encontrado.");
            break;
        case 5:
            id = inteiro("ID: ");
            printf("%s\n", excluir_recurso(c, id) ? "Excluido." : "Nao encontrado.");
            break;
        }
        if (op)
            pausa();
    } while (op);
}

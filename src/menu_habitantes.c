#include <stdio.h>
#include "habitantes.h"
#include "interface.h"

static Habitante ler(void)
{
    Habitante h = {0};

    texto("Nome: ", h.nome, sizeof h.nome);
    h.idade = inteiro("Idade: ");
    texto("Setor: ", h.setor, sizeof h.setor);
    texto("Profissao: ", h.profissao, sizeof h.profissao);
    h.ativo = 1;
    return h;
}

void menu_habitantes(Colonia *c)
{
    int op, id;
    Habitante h;
    Habitante *p;

    do
    {
        tela("PERSONNEL DATABASE");
        printf("1 Cadastrar  2 Listar  3 Consultar  4 Alterar  5 Excluir  0 Voltar\n");
        op = inteiro("Opcao: ");
        switch (op)
        {
        case 1:
            h = ler();
            id = inserir_habitante(c, &h);
            printf("ID gerado: %d\n", id);
            break;
        case 2:
            listar_habitantes(c);
            break;
        case 3:
            id = inteiro("ID: ");
            p = buscar_habitante(c, id);
            if (p)
                printf("%s, %d anos, %s\n", p->nome, p->idade, p->setor);
            else
                printf("Nao encontrado.\n");
            break;
        case 4:
            id = inteiro("ID: ");
            h = ler();
            printf("%s\n", alterar_habitante(c, id, &h) ? "Alterado." : "Nao encontrado.");
            break;
        case 5:
            id = inteiro("ID: ");
            printf("%s\n", excluir_habitante(c, id) ? "Excluido." : "Nao encontrado.");
            break;
        }
        if (op)
            pausa();
    } while (op);
}

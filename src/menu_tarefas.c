#include <stdio.h>
#include "tarefas.h"
#include "interface.h"

static Tarefa ler(void)
{
    Tarefa t = {0};

    texto("Descricao: ", t.descricao, sizeof t.descricao);
    texto("Setor: ", t.setor, sizeof t.setor);
    t.responsavel_id = inteiro("ID responsavel (0 nenhum): ");
    t.prioridade = inteiro("Prioridade 1-5: ");
    t.status = inteiro("Status 0 pendente, 1 andamento, 2 concluida, 3 cancelada: ");
    if (t.status < 0 || t.status > 3)
        t.status = 0;
    if (t.prioridade < 1 || t.prioridade > 5)
        t.prioridade = 3;
    return t;
}

void menu_tarefas(Colonia *c)
{
    int op, id;
    Tarefa t;
    Tarefa *p;

    do
    {
        tela("SECTOR OPERATIONS");
        printf("1 Cadastrar  2 Listar  3 Consultar  4 Alterar  5 Excluir  0 Voltar\n");
        op = inteiro("Opcao: ");
        switch (op)
        {
        case 1:
            t = ler();
            printf("ID gerado: %d\n", inserir_tarefa(c, &t));
            break;
        case 2:
            listar_tarefas(c);
            break;
        case 3:
            id = inteiro("ID: ");
            p = buscar_tarefa(c, id);
            if (p)
                printf("%s | %s | status %d\n", p->descricao, p->setor, p->status);
            else
                printf("Nao encontrada.\n");
            break;
        case 4:
            id = inteiro("ID: ");
            t = ler();
            printf("%s\n", alterar_tarefa(c, id, &t) ? "Alterada." : "Nao encontrada.");
            break;
        case 5:
            id = inteiro("ID: ");
            printf("%s\n", excluir_tarefa(c, id) ? "Excluida." : "Nao encontrada.");
            break;
        }
        if (op)
            pausa();
    } while (op);
}

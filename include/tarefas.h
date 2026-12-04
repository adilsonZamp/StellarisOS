#ifndef TAREFAS_H
#define TAREFAS_H

#include "modelos.h"

void menu_tarefas(Colonia *c);
void listar_tarefas(const Colonia *c);
Tarefa *buscar_tarefa(Colonia *c, int id);
int inserir_tarefa(Colonia *c, const Tarefa *t);
int alterar_tarefa(Colonia *c, int id, const Tarefa *t);
int excluir_tarefa(Colonia *c, int id);
#endif

#ifndef RECURSOS_H
#define RECURSOS_H

#include "modelos.h"

void menu_recursos(Colonia *c);
void listar_recursos(const Colonia *c);
Recurso *buscar_recurso(Colonia *c, int id);
int inserir_recurso(Colonia *c, const Recurso *r);
int alterar_recurso(Colonia *c, int id, const Recurso *r);
int excluir_recurso(Colonia *c, int id);
#endif

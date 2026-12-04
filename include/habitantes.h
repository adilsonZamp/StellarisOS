#ifndef HABITANTES_H
#define HABITANTES_H

#include "modelos.h"

void menu_habitantes(Colonia *c);
void listar_habitantes(const Colonia *c);
Habitante *buscar_habitante(Colonia *c, int id);
int inserir_habitante(Colonia *c, const Habitante *h);
int alterar_habitante(Colonia *c, int id, const Habitante *h);
int excluir_habitante(Colonia *c, int id);
#endif

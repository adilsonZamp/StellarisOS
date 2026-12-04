#ifndef COLONIA_H
#define COLONIA_H

#include "modelos.h"

int colonia_inicializar(Colonia *c);
void colonia_liberar(Colonia *c);
int reservar(void **p, size_t *cap, size_t n, size_t tam);
#endif

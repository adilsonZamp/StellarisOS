#include <stdio.h>
#include "colonia.h"
#include "persistencia.h"
#include "menu.h"

int main(void)
{
    Colonia c;

    if (!colonia_inicializar(&c))
    {
        printf("Falha de memoria.\n");
        return 1;
    }

    if (!persistencia_carregar(&c))
        printf("Base nova: nenhum dado anterior encontrado.\n");

    menu_principal(&c);

    if (!persistencia_salvar(&c)) printf("AVISO: falha ao salvar dados.\n");

    colonia_liberar(&c);
    printf("COLONY OS encerrado.\n");
    return 0;
}

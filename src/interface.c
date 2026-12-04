#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "interface.h"

void tela(const char *t)
{
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
    printf("========================================================\n");
    printf("                 C O L O N Y   O S\n");
    printf("             PLANETARY OPERATIONS SYSTEM\n");
    printf("========================================================\n");
    printf(" %s\n", t);
    printf("--------------------------------------------------------\n");
}

void pausa(void)
{
    char b[8];

    printf("ENTER para continuar...\n");
    fgets(b, sizeof b, stdin);
}

void texto(const char *r, char *s, int n)
{
    size_t k;

    printf("%s", r);
    if (!fgets(s, n, stdin))
    {
        *s = 0;
        return;
    }
    k = strlen(s);
    if (k && s[k - 1] == '\n')
        s[k - 1] = 0;
    else
    {
        int x;
        while ((x = getchar()) != '\n' && x != EOF)
        {
        }
    }
}

int inteiro(const char *r)
{
    char b[80], *e;
    long v;

    for (;;)
    {
        texto(r, b, sizeof b);
        v = strtol(b, &e, 10);
        while (isspace((unsigned char)*e))
            e++;
        if (b[0] && !*e)
            return (int)v;
        printf("Numero invalido.\n");
    }
}

float decimal(const char *r)
{
    char b[80], *e;
    float v;

    for (;;)
    {
        texto(r, b, sizeof b);
        v = strtof(b, &e);
        while (isspace((unsigned char)*e))
            e++;
        if (b[0] && !*e)
            return v;
        printf("Numero invalido.\n");
    }
}

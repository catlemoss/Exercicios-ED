#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "tPalavra.h"

struct palavra
{
    char* escrita;
    int frequencia;
};

tPalavra* criaPalavra(char* escrita)
{
    tPalavra* palavra = malloc (sizeof (tPalavra));

    palavra->escrita = strdup(escrita);
    palavra->frequencia = 1;

    return palavra;
}

void liberaPalavra(tPalavra* palavra)
{
    free (palavra->escrita);
    free (palavra);
}

void imprimePalavra(FILE* saida, tPalavra* palavra)
{
    fprintf(saida, "%s %d\n", palavra->escrita, palavra->frequencia);
}

char* getEscritaPalavra(tPalavra* palavra)
{
    return palavra->escrita;
}

int getFrequenciaPalavra(tPalavra* palavra)
{
    return palavra->frequencia;
}

void incrementaFrequencia(tPalavra* palavra)
{
    palavra->frequencia++;
}
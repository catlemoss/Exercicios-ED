#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "tPalavra.h"

struct palavra
{
    char* texto;
    int frequencia;
};

tPalavra* criaPalavra(char* texto)
{
    tPalavra* palavra = malloc(sizeof(tPalavra));

    palavra->texto = strdup(texto);
    palavra->frequencia = 1;

    return palavra;
}

void liberaPalavra(tPalavra* palavra)
{
    free(palavra->texto);
    free(palavra);
}

void imprimePalavra(FILE* saida, tPalavra* palavra)
{
    fprintf(saida, "%s %d\n", palavra->texto, palavra->frequencia);
}

char* getTexto(tPalavra* palavra)
{
    return palavra->texto;
}

int getFreqencia(tPalavra* palavra)
{
    return palavra->frequencia;
}

void incrementaFreq(tPalavra* palavra)
{
    palavra->frequencia++;
}
#ifndef PALAVRA_H
#define PALAVRA_H

#include <stdio.h>

typedef struct palavra tPalavra;

tPalavra* criaPalavra(char* escrita);
void liberaPalavra(tPalavra* palavra);
void imprimePalavra(FILE* saida, tPalavra* palavra);

char* getEscritaPalavra(tPalavra* palavra);
int getFrequenciaPalavra(tPalavra* palavra);

void incrementaFrequencia(tPalavra* palavra);

#endif
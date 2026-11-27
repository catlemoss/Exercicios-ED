#ifndef PALAVRA_H
#define PALAVRA_H

#include <stdio.h>

typedef struct palavra tPalavra;

tPalavra* criaPalavra(char* texto);
void liberaPalavra(tPalavra* palavra);
void imprimePalavra(FILE* saida, tPalavra* palavra);

char* getTexto(tPalavra* palavra);
int getFreqencia(tPalavra* palavra);
void incrementaFreq(tPalavra* palavra);

#endif
#ifndef HASH_H
#define HASH_H

#include "tPalavra.h"

typedef struct hash tHash;

tHash* criaHash(void);
void liberaHash(tHash* tab);

tPalavra* insereHash(tHash* tab, tPalavra* palavra);
tPalavra* palavraMaiorFrequencia(tHash* tab);

void preencheVet(tHash* tab, tPalavra** vet);

int totalPalavrasDistintas(tHash* tab);
int totalPalavrasHash(tHash* tab);
int comparaFreqPalavras(const void* a, const void* b);

#endif
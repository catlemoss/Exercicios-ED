#ifndef ABB_H
#define ABB_H

#include "tPalavra.h"

typedef struct abb tAbb;

tAbb* criaArv(void);
tAbb* insereArv(tAbb* arv, tPalavra* palavra);
tAbb* liberaArv(tAbb* arv);

tPalavra* buscaPalavra(tAbb* arv, char* escrita);
tPalavra* palavraMaiorFrequencia(tAbb* arv);

void imprimeArv(FILE* saida, tAbb* arv);
void preencheVet(tAbb* arv, tPalavra** vet, int* pos);

int totalPalavrasDistintas(tAbb* arv);
int totalPalavrasArv(tAbb* arv);
int comparaFreqPalavras(const void* a, const void* b);

#endif
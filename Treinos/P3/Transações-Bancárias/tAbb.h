#ifndef ABB_H
#define ABB_H

#include "tConta.h"

typedef struct abb tAbb;

tAbb* criaArv(void);
tAbb* insereArv(tAbb* arv, tConta* conta);
tAbb* retiraArv(tAbb* arv, tConta* conta);
tAbb* liberaArv(tAbb* arv);

void imprimeArv(FILE* saida, tAbb* arv);
void preencheVet(tAbb* arv, tConta** vet, int* pos);

tConta* buscaConta(tAbb* arv, int numero);

int ordenaSaldo(const void* a, const void* b);
int elementosArv(tAbb* arv);

#endif
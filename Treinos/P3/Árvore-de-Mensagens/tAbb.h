#ifndef ABB_H
#define ABB_H

#include "tMens.h"

typedef struct abb tAbb;

tAbb* criaArv(void);
tAbb* insereArv(tAbb* arv, tMens* mens);
tAbb* retiraArv(tAbb* arv, tMens* mens);
tAbb* liberaArv(tAbb* arv);

void imprimeArv(FILE* saida, tAbb* arv);
void preencheVet(tAbb* arv, tMens** vet, int* pos);

tMens* buscaMens(tAbb* arv, char* email);
tMens* maiorMensagens(tAbb* arv);

int contaUsuarios(tAbb* arv);
int contaMensagens(tAbb* arv);
int comparaQntMens(const void *a, const void *b);

#endif
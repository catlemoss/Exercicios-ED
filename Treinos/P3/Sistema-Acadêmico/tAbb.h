#ifndef ABB_H
#define ABB_H

#include "tAluno.h"

typedef struct abb tAbb;

tAbb* criaArv(void);
tAbb* insereArv(tAbb* arv, tAluno* aluno);
tAbb* retiraArv(tAbb* arv, tAluno* aluno);
tAbb* liberaArv(tAbb* arv);

void imprimeArv(FILE* saida, tAbb* arv);

tAluno* buscaAluno(tAbb* arv, int matricula);

void preencheVet(tAbb* arv, tAluno** vet, int* pos);

int comparaNomes(const void* a, const void* b);
int comparaCrs(const void* a, const void* b);

int nElementosArv(tAbb* arv);

#endif
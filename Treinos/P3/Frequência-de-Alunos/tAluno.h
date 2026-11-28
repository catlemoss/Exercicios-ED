#ifndef ALUNO_H
#define ALUNO_H

#include <stdio.h>

typedef struct aluno tAluno;

tAluno* criaAluno(char* nome);
void liberaAluno(tAluno* aluno);
void imprimeAluno(FILE* saida, tAluno* aluno);

char* getNome(tAluno* aluno);
int getPresencas(tAluno* aluno);
int getFaltas(tAluno* aluno);

void incrementaFaltas(tAluno* aluno);
void incrementaPresencas(tAluno* aluno);

#endif
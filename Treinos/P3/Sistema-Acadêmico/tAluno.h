#ifndef ALUNO_H
#define ALUNO_H

#include <stdio.h>

typedef struct aluno tAluno;

tAluno* criaAluno(int matriclua, char* nome, float cr);
void liberaAluno(tAluno* aluno);
void imprimeAluno(FILE* saida, tAluno* aluno);

int getMatricula(tAluno* aluno);
char* getNome(tAluno* aluno);
float getCr(tAluno* aluno);

void atualizaCr(tAluno* aluno, float newCr);

#endif
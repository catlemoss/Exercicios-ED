#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "tAluno.h"

struct aluno
{
    int matricula;
    char* nome;
    float cr;
};

tAluno* criaAluno(int matriclua, char* nome, float cr)
{
    tAluno* aluno = malloc (sizeof(tAluno));

    aluno->matricula = matriclua;
    aluno->cr = cr;

    aluno->nome = strdup(nome);

    return aluno;
}

void liberaAluno(tAluno* aluno)
{
    free (aluno->nome);
    free (aluno);
}

void imprimeAluno(FILE* saida, tAluno* aluno)
{
    fprintf(saida, "%d %s %.2f\n", aluno->matricula, aluno->nome, aluno->cr);
}

int getMatricula(tAluno* aluno)
{
    return aluno->matricula;
}

char* getNome(tAluno* aluno)
{
    return aluno->nome;
}

float getCr(tAluno* aluno)
{
    return aluno->cr;
}

void atualizaCr(tAluno* aluno, float newCr)
{
    aluno->cr = newCr;
}
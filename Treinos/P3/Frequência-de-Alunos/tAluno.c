#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "tAluno.h"

struct aluno
{
    char* nome;
    int presencas;
    int faltas;
};

tAluno* criaAluno(char* nome)
{
    tAluno* aluno = malloc (sizeof (tAluno));

    aluno->nome = strdup(nome);
    aluno->presencas = 0;
    aluno->faltas = 0;

    return aluno;
}

void liberaAluno(tAluno* aluno)
{
    free (aluno->nome);
    free (aluno);
}

void imprimeAluno(FILE* saida, tAluno* aluno)
{
    fprintf(saida, "%s %dP %dF\n", aluno->nome, aluno->presencas, aluno->faltas);
}

char* getNome(tAluno* aluno)
{
    return aluno->nome;
}

int getPresencas(tAluno* aluno)
{
    return aluno->presencas;
}

int getFaltas(tAluno* aluno)
{
    return aluno->faltas;
}

void incrementaFaltas(tAluno* aluno)
{
    aluno->faltas++;
}

void incrementaPresencas(tAluno* aluno)
{
    aluno->presencas++;
}
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "tAbb.h"

struct abb
{
    tAluno* info;

    struct abb* esq;
    struct abb* dir;
};

tAbb* criaArv(void)
{
    return NULL;
}

tAbb* insereArv(tAbb* arv, tAluno* aluno)
{
    if (arv == NULL)
    {
        arv = malloc (sizeof(tAbb));

        arv->info = aluno;

        arv->esq = NULL;
        arv->dir = NULL;
    }

    else if (strcmp(getNome(aluno), getNome(arv->info)) < 0)
    {
        arv->esq = insereArv(arv->esq, aluno);
    }

    else if (strcmp(getNome(aluno), getNome(arv->info)) > 0)
    {
        arv->dir = insereArv(arv->dir, aluno);
    }

    return arv;
}

tAbb* retiraArv(tAbb* arv, tAluno* aluno)
{
    if (strcmp(getNome(aluno), getNome(arv->info)) < 0)
    {
        arv->dir = retiraArv(arv->dir, aluno);
    }

    else if (strcmp(getNome(aluno), getNome(arv->info)) > 0)
    {
        arv->esq = retiraArv(arv->esq, aluno);
    }

    else
    {
        if (arv->esq == NULL && arv->dir == NULL)
        {
            liberaAluno(arv->info);
            free (arv);

            return NULL;
        }

        else if (arv->esq == NULL)
        {
            tAbb* aux = arv->dir;

            liberaAluno(arv->info);
            free (arv);

            return aux;
        }

        else if (arv->dir == NULL)
        {
            tAbb* aux = arv->esq;

            liberaAluno(arv->info);
            free (arv);

            return aux;
        }

        else
        {
            tAbb* aux = arv->esq;

            while (aux->dir != NULL)
            {
                aux = aux->dir;
            }

            tAluno* ant = arv->info;

            arv->info = aux->info;
            aux->info = ant;

            arv->esq = retiraArv(arv->esq, ant);
        }
    }

    return arv;
}

tAbb* liberaArv(tAbb* arv)
{
    if (arv != NULL)
    {
        liberaArv(arv->esq);
        liberaArv(arv->dir);

        liberaAluno(arv->info);
        free (arv);
    }

    return NULL;
}

void imprimeArv(FILE* saida, tAbb* arv)
{
    if (arv != NULL)
    {
        imprimeArv(saida, arv->esq);
        
        imprimeAluno(saida, arv->info);

        imprimeArv(saida, arv->dir);
    }
}

tAluno* buscaAluno(tAbb* arv, char* nome)
{
    if (arv == NULL) return NULL;

    if (strcmp(getNome(arv->info), nome) < 0)
    {
        return buscaAluno(arv->dir, nome);
    }

    else if (strcmp(getNome(arv->info), nome) > 0)
    {
        return buscaAluno(arv->esq, nome);
    }

    else return arv->info;
}
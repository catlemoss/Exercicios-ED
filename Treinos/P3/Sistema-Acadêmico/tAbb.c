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
        arv = malloc (sizeof (tAbb));

        arv->info = aluno;

        arv->esq = NULL;
        arv->dir = NULL;
    }

    else
    {
        if (getMatricula(arv->info) > getMatricula(aluno))
        {
            arv->esq = insereArv(arv->esq, aluno);
        }

        else if (getMatricula(arv->info) < getMatricula(aluno))
        {
            arv->dir = insereArv(arv->dir, aluno);
        }

        else
        {
            atualizaCr(arv->info, getCr(aluno));
            liberaAluno(aluno);
        }
    }

    return arv;
}

tAbb* retiraArv(tAbb* arv, tAluno* aluno)
{
    if (getMatricula(arv->info) > getMatricula(aluno))
    {
        arv->esq = retiraArv(arv->esq, aluno);
    }

    else if (getMatricula(arv->info) < getMatricula(aluno))
    {
        arv->dir = retiraArv(arv->dir, aluno);
    }

    else
    {
        if (arv->esq == NULL && arv->dir == NULL)
        {
            liberaAluno(arv->info);
            free (arv);

            return NULL;
        }

        else if (arv->dir == NULL)
        {
            tAbb* aux = arv->esq;

            liberaAluno(arv->info);
            free (arv);

            return aux;
        }

        else if (arv->esq == NULL)
        {
            tAbb* aux = arv->dir;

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

tAluno* buscaAluno(tAbb* arv, int matricula)
{
    if (getMatricula(arv->info) > matricula)
    {
        return buscaAluno(arv->esq, matricula);
    }

    else if (getMatricula(arv->info) < matricula)
    {
        return buscaAluno(arv->dir, matricula);
    }

    else return arv->info;
}

void preencheVet(tAbb* arv, tAluno** vet, int* pos)
{
    if (arv == NULL) return;

    preencheVet(arv->esq, vet, pos);

    vet[*pos] = arv->info;
    (*pos)++;

    preencheVet(arv->dir, vet, pos);
}

int comparaNomes(const void* a, const void* b)
{
    tAluno* const* newA = a;
    tAluno* const* newB = b;

    return strcmp(getNome(*newA), getNome(*newB));
}

int comparaCrs(const void* a, const void* b)
{
    tAluno* const* newA = a;
    tAluno* const* newB = b;

    if (getCr(*newA) < getCr(*newB)) return -1;
    else if (getCr(*newA) > getCr(*newB)) return 1;
    else return strcmp(getNome(*newA), getNome(*newB));
}


int nElementosArv(tAbb* arv)
{
    if (arv == NULL) return 0;

    int esq = nElementosArv(arv->esq);
    int dir = nElementosArv(arv->dir);

    return esq + dir + 1;
}
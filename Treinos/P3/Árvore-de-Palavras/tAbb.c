#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "tAbb.h"

struct abb
{
    tPalavra* info;

    struct abb* esq;
    struct abb* dir;
};

tAbb* criaArv(void)
{
    return NULL;
}

tAbb* insereArv(tAbb* arv, tPalavra* palavra)
{
    if (arv == NULL)
    {
        arv = malloc (sizeof (tAbb));

        arv->info = palavra;

        arv->esq = NULL;
        arv->dir = NULL;
    }

    else if (strcmp(getEscritaPalavra(palavra), getEscritaPalavra(arv->info)) < 0)
    {
        arv->esq = insereArv(arv->esq, palavra);
    }

    else if (strcmp(getEscritaPalavra(palavra), getEscritaPalavra(arv->info)) > 0)
    {
        arv->dir = insereArv(arv->dir, palavra);
    }

    else
    {
        incrementaFrequencia(arv->info);
        liberaPalavra(palavra);
    }

    return arv;
}

tAbb* liberaArv(tAbb* arv)
{
    if (arv != NULL)
    {
        liberaArv(arv->esq);
        liberaArv(arv->dir);

        liberaPalavra(arv->info);
        free (arv);
    }

    return NULL;
}

tPalavra* buscaPalavra(tAbb* arv, char* escrita)
{
    if (arv == NULL) return NULL;

    if (strcmp(getEscritaPalavra(arv->info), escrita) > 0)
    {
        return buscaPalavra(arv->esq, escrita);
    }

    else if (strcmp(getEscritaPalavra(arv->info), escrita) < 0)
    {
        return buscaPalavra(arv->dir, escrita);
    }

    return arv->info;
}

tPalavra* palavraMaiorFrequencia(tAbb* arv)
{
    if (arv == NULL) return NULL;

    tPalavra* esq = palavraMaiorFrequencia(arv->esq);
    tPalavra* dir = palavraMaiorFrequencia(arv->dir);

    tPalavra* maior = arv->info;

    if (esq != NULL && getFrequenciaPalavra(maior) < getFrequenciaPalavra(esq)) maior = esq;
    if (dir != NULL && getFrequenciaPalavra(maior) < getFrequenciaPalavra(dir)) maior = dir;

    return maior;
}

void imprimeArv(FILE* saida, tAbb* arv)
{
    if (arv != NULL)
    {
        imprimePalavra(saida, arv->info);

        imprimeArv(saida, arv->esq);
        imprimeArv(saida, arv->dir);
    }
}

void preencheVet(tAbb* arv, tPalavra** vet, int* pos)
{
    if (arv == NULL) return;

    preencheVet(arv->esq, vet, pos);

    vet[*pos] = arv->info;
    (*pos)++;

    preencheVet(arv->dir, vet, pos);
}

int totalPalavrasDistintas(tAbb* arv)
{
    if (arv == NULL) return 0;

    int esq = totalPalavrasDistintas(arv->esq);
    int dir = totalPalavrasDistintas(arv->dir);

    return esq + dir +1;
}

int totalPalavrasArv(tAbb* arv)
{
    if (arv == NULL) return 0;

    int esq = totalPalavrasArv(arv->esq);
    int dir = totalPalavrasArv(arv->dir);

    return esq + dir + getFrequenciaPalavra(arv->info);
}

int comparaFreqPalavras(const void* a, const void* b)
{
    tPalavra* const* newA = a;
    tPalavra* const* newB = b;

    int qntA = getFrequenciaPalavra(*newA);
    int qntB = getFrequenciaPalavra(*newB);

    if (qntA < qntB) return -1;
    else if (qntA > qntB) return 1;
    else return strcmp(getEscritaPalavra(*newA), getEscritaPalavra(*newB));
}
#include <stdio.h>
#include <stdlib.h>

#include "tAbb.h"

struct abb
{
    tConta* info;

    struct abb* esq;
    struct abb* dir;    
};

tAbb* criaArv(void)
{
    return NULL;
}

tAbb* insereArv(tAbb* arv, tConta* conta)
{
    if (arv == NULL)
    {
        arv = malloc (sizeof (tAbb));

        arv->info = conta;

        arv->esq = NULL;
        arv->dir = NULL;
    }

    else if (getNumero(arv->info) > getNumero(conta))
    {
        arv->esq = insereArv(arv->esq, conta);
    }

    else if (getNumero(arv->info) < getNumero(conta))
    {
        arv->dir = insereArv(arv->dir, conta);
    }

    else
    {
        atualizaConta(arv->info, getTransacao(conta), getValor(conta));
        liberaConta(conta);
    }

    return arv;
}

tAbb* retiraArv(tAbb* arv, tConta* conta)
{
    if (getNumero(arv->info) > getNumero(conta))
    {
        arv->esq = retiraArv(arv->esq, conta);
    }

    else if (getNumero(arv->info) < getNumero(conta))
    {
        arv->dir = retiraArv(arv->dir, conta);
    }

    else
    {
        if (arv->esq == NULL && arv->dir == NULL)
        {
            liberaConta(arv->info);
            free (arv);

            return NULL;
        }

        else if (arv->dir == NULL)
        {
            tAbb* aux = arv->esq;

            liberaConta(arv->info);
            free (arv);

            return aux;
        }

        else if (arv->esq == NULL)
        {
            tAbb* aux = arv->esq;

            while (aux->dir != NULL)
            {
                aux = aux->dir;
            }

            tConta* ant = arv->info;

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

        liberaConta(arv->info);
        free (arv);
    }

    return NULL;
}

void imprimeArv(FILE* saida, tAbb* arv)
{
    if (arv != NULL)
    {
        imprimeArv(saida, arv->esq);

        imprimeConta(saida, arv->info);

        imprimeArv(saida, arv->dir);
    }
}

tConta* buscaConta(tAbb* arv, int numero)
{
    if (getNumero(arv->info) > numero)
    {
        return buscaConta(arv->esq, numero);
    }

    else if (getNumero(arv->info) < numero)
    {
        return buscaConta(arv->dir, numero);
    }

    else return arv->info;
}

void preencheVet(tAbb* arv, tConta** vet, int* pos)
{
    if (arv == NULL) return;

    preencheVet(arv->esq, vet, pos);

    vet[*pos] = arv->info;
    (*pos)++;

    preencheVet(arv->dir, vet, pos);
}

int ordenaSaldo(const void* a, const void* b)
{
    tConta* const* newA = a;
    tConta* const* newB = b;

    if (getValor(*newA) < getValor(*newB)) return 1;
    else if (getValor(*newA) > getValor(*newB)) return -1;
    else return 0;
}

int elementosArv(tAbb* arv)
{
    if (arv == NULL) return 0;

    int esq = elementosArv(arv->esq);
    int dir = elementosArv(arv->dir);

    return esq + dir + 1;
}
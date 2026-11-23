#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "tAbb.h"

struct abb
{
    tMens* info;

    struct abb* esq;
    struct abb* dir;
};

tAbb* criaArv(void)
{
    return NULL;
}

tAbb* insereArv(tAbb* arv, tMens* mens)
{
    if (arv == NULL)
    {
        arv = malloc (sizeof(tAbb));

        arv->info = mens;

        arv->esq = NULL;
        arv->dir = NULL;
    }

    else if (strcmp(getEmail(mens), getEmail(arv->info)) < 0)
    {
        arv->esq = insereArv(arv->esq, mens);
    }

    else if (strcmp(getEmail(mens), getEmail(arv->info)) > 0)
    {
        arv->dir = insereArv(arv->dir, mens);
    }

    else insereMens(arv->info, mens);

    return arv;
}

tAbb* retiraArv(tAbb* arv, tMens* mens)
{
    if (arv == NULL || mens == NULL) return arv;

    if (strcmp(getEmail(arv->info), getEmail(mens)) > 0)
    {
        arv->esq = retiraArv(arv->esq, mens);
    }

    else if (strcmp(getEmail(arv->info), getEmail(mens)) < 0)
    {
        arv->dir = retiraArv(arv->dir, mens);
    }

    // achamos o nó
    else
    {
        // sem kids
        if (arv->esq == NULL && arv->dir == NULL)
        {
            liberaMens(arv->info);
            free (arv);

            return NULL;
        }

        // kid na right
        else if (arv->esq == NULL)
        {
            tAbb* aux = arv->dir;

            liberaMens(arv->info);
            free (arv);

            return aux;
        }

        // kid na left
        else if (arv->dir == NULL)
        {
            tAbb* aux = arv->esq;

            liberaMens(arv->info);
            free (arv);

            return aux;
        }

        // o nó tem 2 filhos
        else
        {
            tAbb* aux = arv->esq;

            while (aux->dir != NULL)
            {
                aux = aux->dir;
            }

            tMens* old = arv->info;

            arv->info = aux->info;
            aux->info = old;

            arv->esq = retiraArv(arv->esq, old);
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

        liberaMens(arv->info);
        free (arv);
    }

    return NULL;
}

void imprimeArv(FILE* saida, tAbb* arv)
{
    if (arv != NULL)
    {
        fprintf(saida, "%s\n", getEmail(arv->info));
        imprimeMens(saida, arv->info);

        imprimeArv(saida, arv->esq);
        imprimeArv(saida, arv->dir);
    }
}

tMens* buscaMens(tAbb* arv, char* email)
{
    if (arv == NULL) return NULL;

    if (strcmp(getEmail(arv->info), email) > 0)
    {
        return buscaMens(arv->esq, email);
    }

    else if (strcmp(getEmail(arv->info), email) < 0)
    {
        return buscaMens(arv->dir, email);
    }

    return arv->info;
}

int contaUsuarios(tAbb* arv)
{
    if (arv == NULL) return 0;

    int esq = contaUsuarios(arv->esq);
    int dir = contaUsuarios(arv->dir);

    return esq + dir +1;
}

int contaMensagens(tAbb* arv)
{
    if (arv == NULL) return 0;

    int esq = contaMensagens(arv->esq);
    int dir = contaMensagens(arv->dir);

    return esq + dir + contaListaMens(arv->info);
}

tMens* maiorMensagens(tAbb* arv)
{
    if (arv == NULL) return NULL;

    tMens* esq = maiorMensagens(arv->esq);
    tMens* dir = maiorMensagens(arv->dir);

    tMens* maior = arv->info;
    
    if (esq != NULL && contaListaMens(maior) < contaListaMens(esq)) maior = esq;
    if (dir != NULL && contaListaMens(maior) < contaListaMens(dir)) maior = dir;

    return maior;
}

void preencheVet(tAbb* arv, tMens** vet, int* pos)
{
    if (arv == NULL) return;

    preencheVet(arv->esq, vet, pos);

    vet[*pos] = arv->info;
    (*pos)++;

    preencheVet(arv->dir, vet, pos);
}

int comparaQntMens(const void *a, const void *b)
{
	tMens* const* newA = a;
    tMens* const* newB = b;

    int qntA = contaListaMens(*newA);
    int qntB = contaListaMens(*newB);

    if (qntA < qntB) return -1;
    else if (qntA > qntB) return 1;
    else return strcmp(getEmail(*newA), getEmail(*newB));
}

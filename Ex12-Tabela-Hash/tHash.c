#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "tHash.h"

#define DIM_INI 7
#define MULT 1.947
#define PERC_HASH 0.75

struct hash
{
    int n;
    int dim;
    tPalavra** vet;
};

tHash* criaHash(void)
{
    tHash* tab = malloc(sizeof(tHash));

    tab->n = 0;
    tab->dim = DIM_INI;

    tab->vet = malloc(tab->dim * sizeof(tPalavra*));

    for (int i = 0; i < tab->dim; i++)
    {
        tab->vet[i] = NULL;
    }

    return tab;
}

// aux para calc da pos inicial da palavra
static int calculaHash(tHash* tab, tPalavra* palavra)
{
    int soma = 0;
    char* texto = getTexto(palavra);

    for (int i = 0; texto[i] != '\0'; i++)
    {
        soma += texto[i];
    }

    return soma % tab->dim;
}

// aux para aumentar a hash
static void redimensiona(tHash* tab)
{
    int oldDim = tab->dim;
    tPalavra** oldVet = tab->vet;

    tab->n = 0;
    tab->dim *= MULT;

    tab->vet = malloc(tab->dim * sizeof(tPalavra*));

    for (int i = 0; i < tab->dim; i++)
    {
        tab->vet[i] = NULL;
    }

    // recoloca os tad na nova tab
    for (int i = 0; i < oldDim; i++)
    {
        if (oldVet[i] != NULL)
        {
            insereHash(tab, oldVet[i]);
        }
    }

    free(oldVet);
}

tPalavra* insereHash(tHash* tab, tPalavra* palavra)
{
    if (tab->n > PERC_HASH*tab->dim)
    {
        redimensiona(tab);
    }

    int hash = calculaHash(tab, palavra);

    while (tab->vet[hash] != NULL)
    {
        // palavra já existe
        if (strcmp(getTexto(tab->vet[hash]), getTexto(palavra)) == 0)
        {
            incrementaFreq(tab->vet[hash]);
            liberaPalavra(palavra);

            return tab->vet[hash];
        }

        // colisão vai para a prox pos
        hash = (hash + 1) % tab->dim;
    }

    // casa vazia
    tab->vet[hash] = palavra;
    tab->n++;

    return palavra;
}

int totalPalavrasDistintas(tHash* tab)
{
    return tab->n;
}

int totalPalavrasHash(tHash* tab)
{
    int total = 0;

    for (int i = 0; i < tab->dim; i++)
    {
        if (tab->vet[i] != NULL)
        {
            total += getFreqencia(tab->vet[i]);
        }
    }

    return total;
}

tPalavra* palavraMaiorFrequencia(tHash* tab)
{
    tPalavra* maior = NULL;

    for (int i = 0; i < tab->dim; i++)
    {
        tPalavra* atual = tab->vet[i];

        if (atual == NULL) continue;    // nao pode acessar os espaços entre os numeros fia

        if (maior == NULL || getFreqencia(atual) > getFreqencia(maior))
        {
            maior = atual;
        }

        else if (getFreqencia(atual) == getFreqencia(maior) && strcmp(getTexto(atual), getTexto(maior)) < 0)
        {
            maior = atual;
        }
    }

    return maior;
}

void preencheVet(tHash* tab, tPalavra** vet)
{
    int pos = 0;

    for (int i = 0; i < tab->dim; i++)
    {
        if (tab->vet[i] != NULL)
        {
            vet[pos] = tab->vet[i];
            pos++;
        }
    }
}

int comparaFreqPalavras(const void* a, const void* b)
{
    tPalavra* const* newA = a;
    tPalavra* const* newB = b;

    int qntA = getFreqencia(*newA);
    int qntB = getFreqencia(*newB);

    if (qntA < qntB) return -1;
    else if (qntA > qntB) return 1;
    else return strcmp(getTexto(*newA), getTexto(*newB));
}

void liberaHash(tHash* tab)
{
    for (int i = 0; i < tab->dim; i++)
    {
        if (tab->vet[i] != NULL)
        {
            liberaPalavra(tab->vet[i]);
        }
    }

    free(tab->vet);
    free(tab);
}
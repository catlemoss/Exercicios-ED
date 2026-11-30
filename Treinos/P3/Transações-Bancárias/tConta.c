#include <stdio.h>
#include <stdlib.h>

#include "tConta.h"

struct conta
{
    int numero;
    char transacao;
    float valor;
};

tConta* criaConta(int numero, char transacao, float valor)
{
    tConta* conta = malloc (sizeof (tConta));

    conta->numero = numero;
    conta->transacao = transacao;
    conta->valor = valor;

    return conta;
}

void liberaConta(tConta* conta)
{
    free (conta);
}

void imprimeConta(FILE* saida, tConta* conta)
{
    fprintf(saida, "%d %.2f\n", conta->numero, conta->valor);
}

int getNumero(tConta* conta)
{
    return conta->numero;
}

char getTransacao(tConta* conta)
{
    return conta->transacao;
}

float getValor(tConta* conta)
{
    return conta->valor;
}

void atualizaConta(tConta* conta, char transacao, float valor)
{
    if (transacao == 'D')
    {
        conta->valor += valor;
    }

    else if (transacao == 'R')
    {
        conta->valor -= valor;
    }
}
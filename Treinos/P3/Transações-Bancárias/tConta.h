#ifndef CONTA_H
#define CONTA_H

#include <stdio.h>

typedef struct conta tConta;

tConta* criaConta(int numero, char transacao, float valor);

void liberaConta(tConta* conta);
void imprimeConta(FILE* saida, tConta* conta);

int getNumero(tConta* conta);
char getTransacao(tConta* conta);
float getValor(tConta* conta);

void atualizaConta(tConta* conta, char transacao, float valor);

#endif
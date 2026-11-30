#include <stdio.h>
#include <stdlib.h>

#include "tAbb.h"

int main ()
{
    FILE* entrada = fopen("entrada.txt", "r");
    if (entrada == NULL) exit(1);

    tAbb* arv = criaArv();

    int numero;
    char transacao;
    float valor;

    while (fscanf(entrada, "%d %c %f\n", &numero, &transacao, &valor) == 3)
    {
        tConta* conta = criaConta(numero, transacao, valor);
        arv = insereArv(arv, conta);
    }

    FILE* saida = fopen("saida.txt", "w");
    if (saida == NULL) exit(1);

    imprimeArv(saida, arv);
    fprintf(saida, "============================\n");

    int contas = elementosArv(arv);

    int pos = 0;
    tConta** vet = malloc (contas * sizeof(tConta*));

    preencheVet(arv, vet, &pos);
    qsort(vet, contas, sizeof(tConta*), ordenaSaldo);
    
    for (int i = 0; i < contas; i++)
    {
        imprimeConta(saida, vet[i]);
    }

    free (vet);
    liberaArv(arv);

    fclose(entrada);
    fclose(saida);

    return 0;
}
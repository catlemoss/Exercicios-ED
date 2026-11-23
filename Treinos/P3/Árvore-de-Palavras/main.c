#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "tAbb.h"

#define MAX_STRING 100

int main ()
{
    FILE* entrada = fopen("entrada.txt", "r");
    if (entrada == NULL) exit(1);

    tAbb* arv = criaArv();

    char* escrita = malloc (MAX_STRING * sizeof(char));

    while (fscanf(entrada, "%99s ", escrita) == 1)
    {
        int tam = strlen(escrita);

        if (tam > 0 && escrita[tam - 1] == '.')
        {
            escrita[tam - 1] = '\0';
        }

        tPalavra* palavra = criaPalavra(escrita);
        arv = insereArv(arv, palavra);
    }
    free (escrita);

    int nDiferentes = totalPalavrasDistintas(arv);
    tPalavra** vet = malloc (nDiferentes * sizeof(tPalavra*));

    int pos = 0;
    preencheVet(arv, vet, &pos);
    qsort(vet, nDiferentes, sizeof(tPalavra*), comparaFreqPalavras);

    FILE* saida = fopen("saida.txt", "w");

    for (int i = 0; i < nDiferentes; i++)
    {
        imprimePalavra(saida, vet[i]);
    }

    fprintf(saida, "\n------------------------\n");
    fprintf(saida, "%d palavras distintas encontradas\n", totalPalavrasDistintas(arv));
    fprintf(saida, "%d palavras no total\n", totalPalavrasArv(arv));

    tPalavra* maior = palavraMaiorFrequencia(arv);
    fprintf(saida, "%s é a palavra de maior frequência (%d)\n", getEscritaPalavra(maior), getFrequenciaPalavra(maior));

    free(vet);
    liberaArv(arv);

    fclose (entrada);
    fclose (saida);

    return 0;
}
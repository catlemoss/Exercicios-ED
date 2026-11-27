#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "tHash.h"

#define MAX_STRING 100

int main(void)
{
    FILE* entrada = fopen("entrada.txt", "r");
    if (entrada == NULL) exit(1);

    tHash* tabela = criaHash();

    char* texto = malloc (MAX_STRING * sizeof(char));

    while (fscanf(entrada, "%99s", texto) == 1)
    {
        int len = strlen(texto);

        if (len > 0 && texto[len - 1] == '.')
        {
            texto[len - 1] = '\0';
        }

        tPalavra* palavra = criaPalavra(texto);
        insereHash(tabela, palavra);
    }
    free (texto);

    int nDiferentes = totalPalavrasDistintas(tabela);
    tPalavra** vet = malloc(nDiferentes * sizeof(tPalavra*));

    preencheVet(tabela, vet);
    qsort(vet, nDiferentes, sizeof(tPalavra*), comparaFreqPalavras);

    FILE* saida = fopen("saida.txt", "w");
    if (saida == NULL) exit(1);

    for (int i = 0; i < nDiferentes; i++)
    {
        imprimePalavra(saida, vet[i]);
    }

    fprintf(saida, "\n------------------------\n");
    fprintf(saida, "%d palavras distintas encontradas\n", nDiferentes);
    fprintf(saida, "%d palavras no total\n", totalPalavrasHash(tabela));

    tPalavra* maior = palavraMaiorFrequencia(tabela);
    fprintf(saida, "%s é a palavra de maior frequência (%d)\n", getTexto(maior), getFreqencia(maior));

    fclose(entrada);
    fclose(saida);

    free(vet);
    liberaHash(tabela);

    return 0;
}
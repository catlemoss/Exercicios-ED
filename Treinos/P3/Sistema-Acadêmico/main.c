#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "tAbb.h"

#define MAX_STRING 32

void imprimeVet(FILE* saida, tAluno** vet, int tam);

int main ()
{
    FILE* entrada = fopen("entrada.txt", "r");
    if (entrada == NULL) exit(1);

    tAbb* arv = criaArv();

    int matricula;
    char* nome = malloc (MAX_STRING * sizeof(char));
    float cr;

    while (fscanf(entrada, "%d %31s %f\n", &matricula, nome, &cr) == 3)
    {
        tAluno* aluno = criaAluno(matricula, nome, cr);
        arv = insereArv(arv, aluno);
    }
    free (nome);

    FILE* saida = fopen ("saida.txt", "w");
    if (saida == NULL) exit(1);

    imprimeArv(saida, arv);
    fprintf(saida, "============================\n");

    int tam = nElementosArv(arv);

    int pos = 0;
    tAluno** vet = malloc (tam * sizeof(tAluno*));
    preencheVet(arv, vet, &pos);

    qsort(vet, tam, sizeof(tAluno*), comparaNomes);
    imprimeVet(saida, vet, tam);
    fprintf(saida, "============================\n");

    qsort(vet, tam, sizeof(tAluno*), comparaCrs);
    imprimeVet(saida, vet, tam);

    free (vet);
    liberaArv(arv);

    fclose (entrada);
    fclose(saida);

    return 0;
}

void imprimeVet(FILE* saida, tAluno** vet, int tam)
{
    for (int i = 0; i < tam; i++)
    {
        imprimeAluno(saida, vet[i]);
    }
}
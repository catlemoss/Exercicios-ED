#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "tAbb.h"

#define MAX_STRING 32

int main ()
{
    FILE* entrada = fopen("entrada.txt", "r");
    if (entrada == NULL) exit(1);

    tAbb* arv = criaArv();

    int arquivos;
    fscanf(entrada, "N %d\n", &arquivos);

    char* nomes = malloc (MAX_STRING * sizeof(char));

    while (fscanf(entrada, "%31s\n", nomes) == 1)
    {
        tAluno* aluno = criaAluno(nomes);
        arv = insereArv(arv, aluno);
    }
    free (nomes);


    char* txt = malloc (MAX_STRING * sizeof(char));

    char* nome = malloc (MAX_STRING * sizeof(char));;
    char freq;

    for (int i = 1; i <= arquivos; i++)
    {
        snprintf(txt, MAX_STRING, "entrada%d.txt", i);  // recebe o tam da string

        FILE* aulas = fopen(txt, "r");
        if (aulas == NULL) break;

        while (fscanf(aulas, "%31s %c\n", nome, &freq) == 2)
        {
            tAluno* aluno = buscaAluno(arv, nome);

            if (aluno != NULL)
            {
                if (freq == 'P') incrementaPresencas(aluno);
                else if (freq == 'F') incrementaFaltas(aluno);
            }
        }

        fclose(aulas);
    }
    free (txt);
    free (nome);

    FILE* saida = fopen ("saida.txt", "w");
    if (saida == NULL) exit(1);

    imprimeArv(saida, arv);

    liberaArv(arv);

    fclose (entrada);
    fclose (saida);

    return 0;
}
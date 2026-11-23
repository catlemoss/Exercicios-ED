#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "tAbb.h"

#define MAX_STRING 100

int main ()
{
    FILE* entrada = fopen("entrada.txt", "r");
    if (entrada == NULL) exit (1);
    
    char* email = malloc (MAX_STRING * sizeof(char));
    char* texto = malloc (MAX_STRING * sizeof(char));
    
    tAbb* arv = criaArv();
    
    while (fscanf(entrada, "%99s %99[^\n]", email, texto) == 2)
    {
    	tMens* mens = criaMens(email, texto);
    	
    	arv = insereArv(arv, mens);
    }
    
    free (email);
    free (texto);
    
    int users = contaUsuarios(arv);
    tMens** vet = malloc (users * sizeof(tMens*));

    int pos = 0;
    preencheVet(arv, vet, &pos);
    qsort(vet, users, sizeof(tMens*), comparaQntMens);
    
    FILE* saida = fopen("saida.txt", "w");

    for (int i = 0; i < users; i++)
    {
        fprintf(saida, "%s\n", getEmail(vet[i]));
        imprimeMens(saida, vet[i]);

        fprintf(saida, "\n");
    }

    fprintf(saida, "------------------------------------------------------\n");
    fprintf(saida, "Número total de usuários: %d\n", contaUsuarios(arv));
    fprintf(saida, "Número total de mensagens: %d\n", contaMensagens(arv));

    tMens* maior = maiorMensagens(arv);
    fprintf(saida, "Usuário com maior número de mensagens: %s\n", getEmail(maior));

    free (vet);
    liberaArv(arv);

    fclose(entrada);
    fclose(saida);

    return 0;
}

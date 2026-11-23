#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "tMens.h"

struct mens
{
    char* email;
    char* texto;

    struct mens* prox;
};

tMens* criaMens(char* email, char* texto)
{
    tMens* mens = malloc (sizeof(tMens));

    mens->email = malloc ((strlen(email) +1) * sizeof(char));
    mens->texto = malloc ((strlen(texto) +1) * sizeof(char));

    strcpy(mens->email, email);
    strcpy(mens->texto, texto);

    mens->prox = NULL;

    return mens;
}

void liberaMens(tMens* mens)
{
    tMens* atual = mens;

    while (atual != NULL)
    {
        tMens* ant = atual->prox;

        free (atual->email);
        free (atual->texto);

        free (atual);

        atual = ant;
    }
}

void imprimeMens(FILE* saida, tMens* mens)
{
    tMens* atual = mens;

    while (atual != NULL)
    {
        fprintf(saida, "\t%s\n", atual->texto);

        atual = atual->prox;
    }
}

// lista encadeada de mensagens
void insereMens(tMens* lista, tMens* new)
{
    tMens* atual = lista;

    while (atual->prox != NULL)
    {
        atual = atual->prox;
    }

    atual->prox = new;
}

char* getEmail(tMens* mens)
{
    return mens->email;
}

char* getTexto(tMens* mens)
{
    return mens->texto;
}

int contaListaMens(tMens* mens)
{
    tMens* atual = mens;

    int contador = 0;

    while (atual != NULL)
    {
        contador++;
        
        atual = atual->prox;
    }

    return contador;
}

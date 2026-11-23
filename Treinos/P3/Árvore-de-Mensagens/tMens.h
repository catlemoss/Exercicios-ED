#ifndef MENS_H
#define MENS_H

#include <stdio.h>

typedef struct mens tMens;

tMens* criaMens(char* email, char* texto);

void liberaMens(tMens* mens);
void imprimeMens(FILE* saida, tMens* mens);
void insereMens(tMens* lista, tMens* new);

char* getEmail(tMens* mens);
char* getTexto(tMens* mens);

int contaListaMens(tMens* mens);

#endif

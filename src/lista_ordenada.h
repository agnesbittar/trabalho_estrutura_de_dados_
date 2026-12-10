#ifndef LISTA_ORDENADA_H
#define LISTA_ORDENADA_H
#include "processo.h"

typedef struct No {
    Processo *proc;
    struct No *prox;
} No;

No *criar(void);
No *inserir(Processo *p, No *inicio);
Processo *primeiro(const No *inicio);
No *remover_primeiro(No *inicio);
void destruir(No *inicio);

#endif

#include <stdio.h>
#include <stdlib.h>
#include "lista_ordenada.h"

No *criar(void) {
    return NULL;
}

/* Insere mantendo a lista ordenada por precedencia: O(n) */
No *inserir(Processo *p, No *inicio) {
    No *novo = malloc(sizeof(No));
    if (novo == NULL) {
        printf("Erro: sem memoria.\n");
        exit(1);
    }
    novo->proc = p;

    No *atual = inicio;
    No *anterior = NULL;
    while (atual != NULL && processo_tem_precedencia(atual->proc, p)) {
        anterior = atual;
        atual = atual->prox;
    }
    novo->prox = atual;
    if (anterior == NULL) return novo; /* entra na 1a posicao */
    anterior->prox = novo;
    return inicio;
}

Processo *primeiro(const No *inicio) {
    return inicio == NULL ? NULL : inicio->proc;
}

/* Remove o no de maior prioridade: O(1) */
No *remover_primeiro(No *inicio) {
    if (inicio == NULL) return NULL;
    No *resto = inicio->prox;
    free(inicio);
    return resto;
}

void destruir(No *inicio) {
    while (inicio != NULL) inicio = remover_primeiro(inicio);
}

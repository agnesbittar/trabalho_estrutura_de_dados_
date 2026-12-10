#ifndef ESCALONADOR_H
#define ESCALONADOR_H
#include "processo.h"

#define MAX_PROCESSOS 100

typedef struct {
    int idProcesso; /* -1 = CPU ociosa */
    int inicio;
    int fim;
} Segmento;

typedef struct {
    Segmento segmentos[2 * MAX_PROCESSOS];
    int qtd;
} Resultado;

void escalonar_prioridade(Processo *procs, int n, Resultado *r);

#endif

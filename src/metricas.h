#ifndef METRICAS_H
#define METRICAS_H
#include "processo.h"

typedef struct {
    double mediaEspera, mediaRetorno, mediaResposta, vazao;
} MetricasGerais;

int turnaround(const Processo *p);
int espera(const Processo *p);
int resposta(const Processo *p);
MetricasGerais calcular_metricas_gerais(const Processo *procs, int n);

#endif

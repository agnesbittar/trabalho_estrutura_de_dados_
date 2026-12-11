#ifndef SAIDA_H
#define SAIDA_H
#include "escalonador.h"
#include "metricas.h"

void imprimir_ordem(const Resultado *r);
void imprimir_tabela(const Processo *procs, int n);
void imprimir_metricas_gerais(const MetricasGerais *m);
/* largura maxima (em caracteres) da area do grafico */
#define GANTT_LARGURA_MAX 72

void imprimir_gantt(const Resultado *r, const Processo *procs, int n);

#endif

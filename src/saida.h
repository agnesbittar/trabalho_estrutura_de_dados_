#ifndef SAIDA_H
#define SAIDA_H
#include "escalonador.h"
#include "metricas.h"

void imprimir_ordem(const Resultado *r);
void imprimir_tabela(const Processo *procs, int n);
void imprimir_metricas_gerais(const MetricasGerais *m);
void imprimir_gantt(const Resultado *r);

#endif

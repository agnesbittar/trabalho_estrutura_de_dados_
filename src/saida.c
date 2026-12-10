#include <stdio.h>
#include "saida.h"

void imprimir_ordem(const Resultado *r) {
    int i;
    printf("\nOrdem de execucao: ");
    for (i = 0; i < r->qtd; i++)
        if (r->segmentos[i].idProcesso != -1)
            printf("P%d ", r->segmentos[i].idProcesso);
    printf("\n");
}

void imprimir_tabela(const Processo *procs, int n) {
    int i;
    printf("\nID  Chegada Duracao Prior. Inicio Termino Retorno Espera Resposta\n");
    for (i = 0; i < n; i++) {
        const Processo *p = &procs[i];
        printf("P%-3d%7d %7d %6d %6d %7d %7d %6d %8d\n", p->id, p->tempoChegada,
               p->duracao, p->prioridade, p->tempoInicio, p->tempoTermino,
               turnaround(p), espera(p), resposta(p));
    }
}

void imprimir_metricas_gerais(const MetricasGerais *m) {
    printf("\nEspera media:   %.2f\n", m->mediaEspera);
    printf("Retorno medio:  %.2f\n", m->mediaRetorno);
    printf("Resposta media: %.2f\n", m->mediaResposta);
    printf("Vazao:          %.2f processos por unidade de tempo\n", m->vazao);
}

void imprimir_gantt(const Resultado *r) {
    int i;
    printf("\nDiagrama de Gantt:\n|");
    for (i = 0; i < r->qtd; i++) {
        if (r->segmentos[i].idProcesso == -1) printf(" ocioso |");
        else printf("  P%-4d |", r->segmentos[i].idProcesso);
    }
    printf("\n0");
    for (i = 0; i < r->qtd; i++) printf("%9d", r->segmentos[i].fim);
    printf("\n");
}

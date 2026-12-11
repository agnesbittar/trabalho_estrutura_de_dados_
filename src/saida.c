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

/* numero de digitos de v */
static int digitos(int v) {
    int d = 1;
    while (v >= 10) { v /= 10; d++; }
    return d;
}

/* imprime o caractere ch, w vezes */
static void repetir(char ch, int w) {
    while (w-- > 0) putchar(ch);
}

/* Diagrama de Gantt: uma linha por processo e o tempo na horizontal.
   '#' = executando, '.' = esperando na fila, '~' = CPU ociosa.
   Se o tempo total for grande, cada coluna passa a valer varias unidades. */
void imprimir_gantt(const Resultado *r, const Processo *procs, int n) {
    int total = 0, ha_ocioso = 0, i, j, c;
    for (i = 0; i < n; i++)
        if (procs[i].tempoTermino > total) total = procs[i].tempoTermino;
    for (i = 0; i < r->qtd; i++)
        if (r->segmentos[i].idProcesso == -1) ha_ocioso = 1;

    int w = digitos(total) + 1;           /* largura de cada coluna */
    if (w < 3) w = 3;
    int esc = 1;                          /* unidades de tempo por coluna */
    while (((total + esc - 1) / esc) * w > GANTT_LARGURA_MAX) esc++;
    int cols = (total + esc - 1) / esc;

    printf("\nDiagrama de Gantt");
    if (esc > 1) printf(" (cada coluna = %d unidades de tempo)", esc);
    printf(":\n");

    /* eixo do tempo */
    printf("        ");
    for (c = 0; c < cols; c++) printf("%-*d", w, c * esc);
    printf("%d\n", total);

    /* uma linha por processo */
    for (i = 0; i < n; i++) {
        const Processo *p = &procs[i];
        printf("P%-6d|", p->id);
        for (c = 0; c < cols; c++) {
            int a = c * esc, b = a + esc;
            char ch = ' ';
            if (p->tempoInicio < b && p->tempoTermino > a) ch = '#';
            else if (p->tempoChegada < b && p->tempoInicio > a) ch = '.';
            repetir(ch, w);
        }
        printf("|\n");
    }

    /* linha da CPU ociosa (so aparece se houve ociosidade) */
    if (ha_ocioso) {
        printf("%-7s|", "Ocioso");
        for (c = 0; c < cols; c++) {
            int a = c * esc, b = a + esc;
            char ch = ' ';
            for (j = 0; j < r->qtd; j++)
                if (r->segmentos[j].idProcesso == -1 &&
                    r->segmentos[j].inicio < b && r->segmentos[j].fim > a)
                    ch = '~';
            repetir(ch, w);
        }
        printf("|\n");
    }

    printf("\n# executando   . esperando na fila   ~ CPU ociosa\n");
}

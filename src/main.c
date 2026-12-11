#include <stdio.h>
#include <stdlib.h>
#include "saida.h"

/* le um inteiro entre min e max, repetindo ate ser valido */
static int ler_inteiro(const char *msg, int min, int max) {
    char linha[64], sobra;
    int v;
    for (;;) {
        printf("%s", msg);
        if (fgets(linha, sizeof linha, stdin) == NULL) exit(0);
        if (sscanf(linha, "%d %c", &v, &sobra) == 1 && v >= min && v <= max)
            return v;
        printf("Valor invalido (de %d a %d).\n", min, max);
    }
}

int main(void) {
    Processo procs[MAX_PROCESSOS];
    Resultado r;
    int n, i;

    printf("=== Escalonamento por Prioridade (nao preemptivo) ===\n");
    n = ler_inteiro("Quantidade de processos: ", 1, MAX_PROCESSOS);
    for (i = 0; i < n; i++) {
        printf("\nProcesso P%d\n", i + 1);
        int chegada = ler_inteiro("  Chegada: ", 0, 100000);
        int duracao = ler_inteiro("  Duracao: ", 1, 100000);
        int prioridade = ler_inteiro("  Prioridade (menor = mais urgente): ", 0, 100000);
        processo_init(&procs[i], i + 1, chegada, duracao, prioridade);
    }

    escalonar_prioridade(procs, n, &r);

    imprimir_ordem(&r);
    imprimir_tabela(procs, n);
    MetricasGerais m = calcular_metricas_gerais(procs, n);
    imprimir_metricas_gerais(&m);
    imprimir_gantt(&r, procs, n);
    return 0;
}

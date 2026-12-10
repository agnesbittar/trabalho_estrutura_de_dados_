#include <stddef.h>
#include "escalonador.h"
#include "lista_ordenada.h"

static void registrar(Resultado *r, int id, int inicio, int fim) {
    r->segmentos[r->qtd].idProcesso = id;
    r->segmentos[r->qtd].inicio = inicio;
    r->segmentos[r->qtd].fim = fim;
    r->qtd++;
}

void escalonar_prioridade(Processo *procs, int n, Resultado *r) {
    Processo *chegada[MAX_PROCESSOS];
    int i, j;

    /* ordena ponteiros por tempo de chegada (insertion sort) */
    for (i = 0; i < n; i++) {
        Processo *p = &procs[i];
        for (j = i - 1; j >= 0 && chegada[j]->tempoChegada > p->tempoChegada; j--)
            chegada[j + 1] = chegada[j];
        chegada[j + 1] = p;
    }

    No *prontos = criar();
    int tempo = 0, proximo = 0, concluidos = 0;
    r->qtd = 0;

    while (concluidos < n) {
        /* 1) quem ja chegou entra na fila de prontos */
        while (proximo < n && chegada[proximo]->tempoChegada <= tempo)
            prontos = inserir(chegada[proximo++], prontos);

        /* 2) ninguem pronto: CPU ociosa ate a proxima chegada */
        if (prontos == NULL) {
            registrar(r, -1, tempo, chegada[proximo]->tempoChegada);
            tempo = chegada[proximo]->tempoChegada;
            continue;
        }

        /* 3) executa o primeiro da lista ate o fim (nao preemptivo) */
        Processo *p = primeiro(prontos);
        prontos = remover_primeiro(prontos);
        p->tempoInicio = tempo;
        tempo += p->duracao; /* novas chegadas so sao vistas depois disto */
        p->tempoTermino = tempo;
        p->tempoRestante = 0;
        registrar(r, p->id, p->tempoInicio, tempo);
        concluidos++;
    }
    destruir(prontos);
}

#include "processo.h"

void processo_init(Processo *p, int id, int chegada, int duracao, int prioridade) {
    p->id = id;
    p->tempoChegada = chegada;
    p->duracao = duracao;
    p->prioridade = prioridade;
    p->tempoRestante = duracao;
    p->tempoInicio = 0;
    p->tempoTermino = 0;
}

/* Retorna 1 se "a" deve ser atendido antes de "b".
   Desempate: prioridade, depois chegada, depois id. */
int processo_tem_precedencia(const Processo *a, const Processo *b) {
    if (a->prioridade != b->prioridade) return a->prioridade < b->prioridade;
    if (a->tempoChegada != b->tempoChegada) return a->tempoChegada < b->tempoChegada;
    return a->id < b->id;
}

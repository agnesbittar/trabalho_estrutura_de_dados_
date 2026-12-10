#ifndef PROCESSO_H
#define PROCESSO_H

typedef struct {
    int id;
    int tempoChegada;
    int duracao;
    int prioridade;    /* menor valor = maior prioridade */
    int tempoRestante;
    int tempoInicio;   /* primeira vez que recebeu a CPU */
    int tempoTermino;
} Processo;

void processo_init(Processo *p, int id, int chegada, int duracao, int prioridade);
int processo_tem_precedencia(const Processo *a, const Processo *b);

#endif

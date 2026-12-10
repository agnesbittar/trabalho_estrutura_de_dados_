#include "metricas.h"

int turnaround(const Processo *p) { return p->tempoTermino - p->tempoChegada; }
int espera(const Processo *p) { return turnaround(p) - p->duracao; }
int resposta(const Processo *p) { return p->tempoInicio - p->tempoChegada; }

MetricasGerais calcular_metricas_gerais(const Processo *procs, int n) {
    MetricasGerais m = {0, 0, 0, 0};
    int ultimo = 0, i;
    for (i = 0; i < n; i++) {
        m.mediaEspera += espera(&procs[i]);
        m.mediaRetorno += turnaround(&procs[i]);
        m.mediaResposta += resposta(&procs[i]);
        if (procs[i].tempoTermino > ultimo) ultimo = procs[i].tempoTermino;
    }
    m.mediaEspera /= n;
    m.mediaRetorno /= n;
    m.mediaResposta /= n;
    m.vazao = (double)n / ultimo; /* contado desde t = 0 */
    return m;
}

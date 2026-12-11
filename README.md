# Simulador de Escalonamento por Prioridade (não preemptivo)
Trabalho da N2 de estrutura de dados - este repositório contém: código e documentação

IFAC – Sistemas para Internet – Estrutura de Dados – Prof. Jonas Pontes
**Grupo 4:** Ágnes Marcela, Anna Julia e Karina

## Como compilar e executar
    gcc -Wall -Wextra -std=c99 src/*.c -o escalonador
    ./escalonador
Com `make`: `make run`. Para rodar o exemplo no Linux ou Prompt de Comando: `./escalonador < exemplos/entrada.txt`

No PowerShell: `Get-Content exemplos/entrada.txt | ./escalonador`

## Estrutura do repositório
| Arquivo | Responsabilidade |
|---|---|
| `src/main.c` | leitura e validação da entrada |
| `src/processo.h/.c` | struct e regra de desempate |
| `src/lista_ordenada.h/.c` | fila de prontos |
| `src/escalonador.h/.c` | algoritmo |
| `src/metricas.h/.c` | cálculo das métricas |
| `src/saida.h/.c` | ordem de execução, tabela, médias e Gantt (uma linha por processo) |
| `exemplos/entrada.txt` | entrada do exemplo |
| `exemplos/saida.txt` | saída do exemplo |
| `exemplos/gantt.png` | diagrama de Gantt do exemplo em imagem |
| `Makefile` | compilar, executar e limpar |
| `docs/documentacao_escalonamento_grupo4.pdf` | documentação completa |

## Decisões de projeto
- Menor valor de prioridade significa maior prioridade.
- Até 100 processos, com tempos inteiros.
- Quando não há processo pronto, a CPU fica ociosa até a próxima chegada.

## Estrutura de dados
Lista encadeada ordenada, como vista em aula. A inserção custa O(n) e a remoção do primeiro, O(1), pois o próximo a executar está sempre no início. Um heap seria mais eficiente para muitos processos, mas é mais complexo. Um vetor auxiliar, ordenado por *insertion sort*, controla as chegadas.

## Funcionamento
1. Os processos que já chegaram entram na lista.
2. Se a lista estiver vazia, o relógio salta para a próxima chegada.
3. O primeiro da lista é removido e executa até o fim, sem interrupção.
4. Repete até todos terminarem.

Uma limitação é a inanição (*starvation*): processos pouco prioritários podem esperar muito. O envelhecimento (*aging*) reduziria o problema e não foi implementado.

## Desempate
Menor prioridade, depois menor chegada, depois menor ID.

## Métricas
- Retorno (turnaround) = término − chegada
- Espera = retorno − duração
- Resposta = primeiro início − chegada (aqui é igual à espera)
- Médias = soma ÷ quantidade
- Vazão = quantidade ÷ instante do último término (contado desde 0)

## Diagrama de Gantt
Uma linha por processo e o tempo na horizontal, como no modelo de Gantt tradicional:
- `#` = processo executando na CPU
- `.` = processo esperando na fila de prontos
- `~` = CPU ociosa (a linha *Ocioso* só aparece se houve ociosidade)

Se o tempo total for grande, cada coluna passa a valer várias unidades de tempo (o programa avisa no título).

A versão em imagem do exemplo está na seção *Exemplo de execução*, abaixo.

## Exemplo de execução
| Processo | Chegada | Duração | Prioridade |
|---|---|---|---|
| P1 | 0 | 6 | 3 |
| P2 | 2 | 2 | 1 |
| P3 | 3 | 1 | 2 |
| P4 | 12 | 3 | 2 |
| P5 | 12 | 2 | 2 |

Resultado e diagrama de Gantt:

```
Ordem de execucao: P1 P2 P3 P4 P5 

ID  Chegada Duracao Prior. Inicio Termino Retorno Espera Resposta
P1        0       6      3      0       6       6      0        0
P2        2       2      1      6       8       6      4        4
P3        3       1      2      8       9       6      5        5
P4       12       3      2     12      15       3      0        0
P5       12       2      2     15      17       5      3        3

Espera media:   2.40
Retorno medio:  5.20
Resposta media: 2.40
Vazao:          0.29 processos por unidade de tempo

Diagrama de Gantt:
        0  1  2  3  4  5  6  7  8  9  10 11 12 13 14 15 16 17
P1     |##################                                 |
P2     |      ............######                           |
P3     |         ...............###                        |
P4     |                                    #########      |
P5     |                                    .........######|
Ocioso |                           ~~~~~~~~~               |

# executando   . esperando na fila   ~ CPU ociosa
```

Diagrama de Gantt em imagem (barra cheia = executando, tracejada = esperando na fila):

![Diagrama de Gantt do exemplo](exemplos/gantt.png)

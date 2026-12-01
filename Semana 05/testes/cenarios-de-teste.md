# Cenários de teste - TP05 Grafcet e SFC

Simulação manual (mental ou no papel) dos GRAFCETs de `fluxos-sequenciais.drawio`.
Cada tabela lista o estado antes do evento, o evento que ocorre e a marcação
(etapas ativas) resultante. "Marcação" usa a notação `{Xk}` do GRAFCET.

## 1) Processo de mistura

| # | Marcação antes | Evento | Transição | Marcação depois | Observação |
| --- | --- | --- | --- | --- | --- |
| M01 | {0} | `CMD_LIGA=1`, `NV_MIN=1` | T0 | {1} | Início normal do ciclo |
| M02 | {0} | `CMD_LIGA=0` | - | {0} | Sem comando, permanece aguardando |
| M03 | {1} | `NV_MAX=1` antes de 90 s | T1 | {2} | Enchimento concluído a tempo |
| M04 | {1} | 90 s decorridos sem `NV_MAX=1` | T4 | {4} | Falha por tempo esgotado no enchimento |
| M05 | {2} | 30 s decorridos (`30s/X2`) | T2 | {3} | Mistura concluída |
| M06 | {2} | 29 s decorridos | - | {2} | Ainda não atingiu o tempo de mistura |
| M07 | {3} | `NV_MIN=1` | T3 | {0} | Dreno concluído, ciclo reinicia |
| M08 | {4} | `REARME=1` | T5 | {0} | Operador reconhece a falha e reinicia |

## 2) Semáforo (obrigatório)

| # | Marcação antes | Evento | Transição | Marcação depois | Observação |
| --- | --- | --- | --- | --- | --- |
| S01 | {0} | 7,9 s decorridos | - | {0} | Ainda dentro do tempo de vermelho |
| S02 | {0} | 8,0 s decorridos | T0 | {1} | Fronteira exata do tempo |
| S03 | {0} | 8,1 s decorridos (já em {1}) | - | {1} | Transição já deveria ter ocorrido em 8,0 s |
| S04 | {1} | 10,0 s decorridos | T1 | {2} | Fim do verde |
| S05 | {2} | 3,0 s decorridos | T2 | {0} | Fim do amarelo, reinicia o ciclo |
| S06 | {0} | reinício do ciclo (segunda volta) | T0,T1,T2 | {0} | Ciclo deve se repetir indefinidamente com os mesmos tempos |

## 3) Porta automática (adicional)

| # | Marcação antes | Evento | Transição | Marcação depois | Observação |
| --- | --- | --- | --- | --- | --- |
| P01 | {0} | `PRESENCA=1` | T0 | {1} | Início da abertura |
| P02 | {1} | `FC_ABERTA=1` | T1 | {2} | Porta totalmente aberta |
| P03 | {2} | 4 s sem presença (`4s/X2`) | T2 | {3} | Início do fechamento |
| P04 | {3} | `PRESENCA=1` antes de `FC_FECHADA` | T4 | {1} | Reabre por segurança |
| P05 | {3} | `FC_FECHADA=1`, sem presença | T3 | {0} | Ciclo concluído normalmente |
| P06 | {1} (ou {0},{2},{3}) | `EMERGENCIA=1` | T5/T6/T7/T8 | {4} | Emergência é dominante em qualquer etapa |
| P07 | {4} | `RESET=1`, `EMERGENCIA=0` | T9 | {3} | Retoma o fechamento após a emergência |
| P08 | {4} | `RESET=0` | - | {4} | Permanece seguro até o rearme |

## 4) Esteira separadora (adicional)

| # | Marcação antes | Evento | Transição | Marcação depois | Observação |
| --- | --- | --- | --- | --- | --- |
| C01 | {0} | `SENSOR_PECA=1` | T0 | {1} | Peça chega ao leitor |
| C02 | {1} | 0,5 s, `LEITURA_A=1`, `LEITURA_B=0` | T1 | {2} | Peça identificada como tipo A |
| C03 | {1} | 0,5 s, `LEITURA_A=0`, `LEITURA_B=1` | T2 | {3} | Peça identificada como tipo B |
| C04 | {1} | `LEITURA_A=1` e `LEITURA_B=1` | T3 | {7} | Leitura ambígua - falha |
| C05 | {1} | 2 s sem nenhuma leitura | T4 | {7} | Timeout de leitura - falha |
| C06 | {2} | `FDC_IDA_A=1` | T5 | {4} | Desviador A concluiu o avanço |
| C07 | {3} | `FDC_IDA_B=1` | T6 | {4} | Desviador B concluiu o avanço |
| C08 | {4} | 0,3 s (`0,3s/X4`) | T7 | {5} | Confirmação de desvio concluída |
| C09 | {5} | `FDC_VOLTA_A=1` e `FDC_VOLTA_B=1` | T8 | {6} | Ambos os desviadores recolhidos |
| C10 | {6} | `SENSOR_PECA=0` | T9 | {0} | Esteira liberada para a próxima peça |
| C11 | {7} | `REARME=1`, `SENSOR_PECA=0` | T10 | {0} | Falha reconhecida, sistema reinicia |

## 5) Percurso manual (tabela espelhada do diagrama)

| Passo | Marcação ativa | Entradas / eventos | Transição disparada | Nova marcação |
| --- | --- | --- | --- | --- |
| 0 | {E0} | t < 8s | nenhuma | {E0} |
| 1 | {E0} | t = 8s (T0: 8s/X0) | T0 | {E1} |
| 2 | {E1} | t = 10s (T1: 10s/X1) | T1 | {E2} |
| 3 | {E2} | t = 3s (T2: 3s/X2) | T2 | {E0} |

## Resumo de cobertura

- Casos normais: M01, M03, M05, M07, S02, S04, S05, P01-P03, P05, C01-C03, C06-C10.
- Casos de fronteira (tempo): M06, S01, S03, P03, C08.
- Casos de falha/exceção: M04, M08, P06-P08, C04, C05, C11.

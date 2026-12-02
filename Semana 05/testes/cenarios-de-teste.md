# Cenários de teste - TP05 Grafcet e SFC

Simulação manual (mental ou no papel) dos GRAFCETs de `fluxos-sequenciais.drawio`.
Cada tabela lista o estado antes do evento, o evento que ocorre e a marcação
(etapas ativas) resultante. "Marcação" usa a notação `{Xk}` do GRAFCET.



## 2) Semáforo (obrigatório)

| # | Marcação antes | Evento | Transição | Marcação depois | Observação |
| --- | --- | --- | --- | --- | --- |
| S01 | {0} | 7,9 s decorridos | - | {0} | Ainda dentro do tempo de vermelho |
| S02 | {0} | 8,0 s decorridos | T0 | {1} | Fronteira exata do tempo |
| S03 | {0} | 8,1 s decorridos (já em {1}) | - | {1} | Transição já deveria ter ocorrido em 8,0 s |
| S04 | {1} | 10,0 s decorridos | T1 | {2} | Fim do verde |
| S05 | {2} | 3,0 s decorridos | T2 | {0} | Fim do amarelo, reinicia o ciclo |
| S06 | {0} | reinício do ciclo (segunda volta) | T0,T1,T2 | {0} | Ciclo deve se repetir indefinidamente com os mesmos tempos |

#

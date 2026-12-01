
# Casos de teste — TP04 (lógica combinacional)

Preencha a coluna **Obtido** depois de rodar cada circuito no CircuitVerse e no Ladder.

## Portas básicas (só precisa testar uma vez, serve de base para tudo)

| Circuito | Entradas | Esperado | Obtido |
|---|---|---|---|
| AND | A=1; B=1 | 1 | |
| AND | A=1; B=0 | 0 | |
| OR | A=0; B=1 | 1 | |
| NOT | A=0 | 1 | |

## 1 — Partida: M = S · G · ¬E

| S | G | E | M esperado | M obtido (CircuitVerse) | M obtido (Ladder) |
|---|---|---|---|---|---|
| 0 | 0 | 0 | 0 | | |
| 0 | 0 | 1 | 0 | | |
| 0 | 1 | 0 | 0 | | |
| 0 | 1 | 1 | 0 | | |
| 1 | 0 | 0 | 0 | | |
| 1 | 0 | 1 | 0 | | |
| 1 | 1 | 0 | **1** | | |
| 1 | 1 | 1 | 0 | | |

Única linha que liga o motor: S=1, G=1, E=0.

## 2 — Alarme: AL = (T + P) · ¬MNT

| T | P | MNT | AL esperado | Obtido |
|---|---|---|---|---|
| 0 | 0 | 0 | 0 | |
| 0 | 0 | 1 | 0 | |
| 0 | 1 | 0 | 1 | |
| 0 | 1 | 1 | 0 | |
| 1 | 0 | 0 | 1 | |
| 1 | 0 | 1 | 0 | |
| 1 | 1 | 0 | 1 | |
| 1 | 1 | 1 | 0 | |

A manutenção (MNT=1) inibe o alarme em qualquer condição de processo.

## 3 — Intertravamento: MA = CA · ¬MB ; MB = CB · ¬MA

| Caso | CA | CB | MA anterior | MB anterior | Resultado esperado | Obtido |
|---|---|---|---|---|---|---|
| I1 | 0 | 0 | 0 | 0 | ambos desligados | |
| I2 | 1 | 0 | 0 | 0 | MA ligado | |
| I3 | 0 | 1 | 0 | 0 | MB ligado | |
| I4 | 1 | 1 | 0 | 0 | conflito — definir política (ex.: nenhum liga) | |
| I5 | 0 | 1 | 1 | 0 | MB bloqueado (A já está ligado) | |

## 4 — Emergência prioritária

| Caso | Pré-condição | Ação | Esperado | Obtido |
|---|---|---|---|---|
| E1 | S=1, G=1, E=0 (M=1) | E→1 | M=0 | |
| E2 | CA=1 (MA=1) | E→1 | MA=0 | |
| E3 | D=1, G=1, F=0 (V=1) | E→1 | V=0 | |
| E4 | qualquer estado | E=1 | todas as saídas de movimento = 0 | |
| E5 | E=1 depois volta a E=0, com comandos ainda ativos | — | saídas voltam a autorizar normalmente | |

## Adicional 1 — Divergência de sensores (XOR)

| SENS_A | SENS_B | D_XOR esperado | Obtido |
|---|---|---|---|
| 0 | 0 | 0 | |
| 0 | 1 | 1 | |
| 1 | 0 | 1 | |
| 1 | 1 | 0 | |

## Adicional 2 — Ventilação permissiva: V = D · G · ¬F · ¬E (E=0 nesta tabela)

| D | G | F | V esperado | Obtido |
|---|---|---|---|---|
| 0 | 0 | 0 | 0 | |
| 0 | 1 | 0 | 0 | |
| 1 | 0 | 0 | 0 | |
| 1 | 1 | 0 | 1 | |
| 1 | 1 | 1 | 0 | |

Mais o caso com emergência: D=1, G=1, F=0, **E=1** → V=0.

## Adicional 3 — Arbitragem com prioridade A: MA_ARB = CA·¬E ; MB_ARB = CB·¬CA·¬E (E=0 nesta tabela)

| CA | CB | MA_ARB esperado | MB_ARB esperado | Obtido |
|---|---|---|---|---|
| 0 | 0 | 0 | 0 | |
| 1 | 0 | 1 | 0 | |
| 0 | 1 | 0 | 1 | |
| 1 | 1 | **1** | **0** | |

Com CA=CB=1, A sempre vence — sem ambiguidade de ordem de varredura.

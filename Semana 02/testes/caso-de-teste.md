
# Casos de teste — Estação de monitoramento (TP02)

Preencha a coluna **Resultado observado** depois de rodar a simulação no Wokwi.

## Comportamento digital (botão + LED)

| Caso | Entrada | Saída esperada | Resultado observado |
|---|---|---|---|
| D1 | Botão liberado | LED apagado | |
| D2 | Botão pressionado | LED aceso | |
| D3 | Cinco acionamentos seguidos | Cinco respostas corretas | |
| D4 | Botão mantido pressionado | LED permanece aceso | |

## Comportamento integrado (potenciômetro + temperatura + botão)

| Caso | Potenciômetro | Temperatura | Botão | Resposta esperada |
|---|---|---|---|---|
| T1 | 200 | 25 °C | Livre | NORMAL; LED apagado |
| T2 | 500 | 25 °C | Livre | ATENÇÃO |
| T3 | 800 | 25 °C | Livre | ALARME |
| T4 | 200 | 35 °C | Livre | ATENÇÃO |
| T5 | 200 | 45 °C | Livre | ALARME |
| T6 | 200 | 25 °C | Pressionado | NORMAL; LED aceso |
| T7 | — | leitura inválida | Livre | FALHA DE SENSOR |

## Observações
Registre aqui qualquer divergência entre o esperado e o observado, e a causa provável (ex.: limite de 400/750 no potenciômetro, limite de 30/40 °C na temperatura, prioridade falha > alarme > atenção > normal).


# Casos de teste — TP03 (sinais analógicos e digitais)

## A — leitura digital e analógica bruta (botão + potenciômetro)

| Caso | Botão | Potenciômetro | Esperado (bruto) | Resultado |
|---|---|---|---|---|
| A1 | liberado | mínimo | botao=0, bruto≈0 | |
| A2 | pressionado | mínimo | botao=1, bruto≈0 | |
| A3 | liberado | meio | botao=0, bruto≈512 | |
| A4 | liberado | máximo | botao=0, bruto≈1023 | |

O botão nunca deve mudar `estado` nem o LED — ele só aparece na coluna `botao` do CSV.

## B — limites percentuais e falha

| Caso | pct (%) | Esperado |
|---|---|---|
| B1 | -5 | FALHA |
| B2 | 0 | NORMAL |
| B3 | 69,99 | NORMAL |
| B4 | 70,00 | ATENCAO |
| B5 | 84,99 | ATENCAO |
| B6 | 85,00 | PERIGO |
| B7 | 100,00 | PERIGO |
| B8 | 105 | FALHA |

## Q — quantização, escalonamento e transições de estado (ADC de 10 bits)

| Caso | bruto | pct ≈ | Esperado | LED |
|---|---|---|---|---|
| Q1 | 0 | 0,00% | NORMAL | apagado |
| Q2 | 256 | 25,02% | NORMAL | apagado |
| Q3 | 512 | 50,05% | NORMAL | apagado |
| Q4 | 716 | 69,99% | NORMAL | apagado |
| Q5 | 717 | 70,09% | ATENCAO | apagado |
| Q6 | 768 | 75,07% | ATENCAO | apagado |
| Q7 | 869 | 84,95% | ATENCAO | apagado |
| Q8 | 870 | 85,04% | PERIGO | aceso |
| Q9 | 1023 | 100,00% | PERIGO | aceso |

As transições 716→717 e 869→870 são as mais importantes: mostram a mudança exata de estado.

## Exercícios adicionais (ver pasta `adicionais/` e README principal)

| Caso | Descrição | Esperado |
|---|---|---|
| M1–M5 | média móvel enchendo a janela de 5 amostras | média sobe gradualmente |
| M6 | pico isolado (ex.: 620 entre leituras ~500) | filtrado amortece o pico |
| I1–I5 | cálculo inverso 0, 25, 50, 75, 100 °C → mA e V | 4/8/12/16/20 mA; 0/2,5/5/7,5/10 V |
| G1 | corrente 3,2 mA (abaixo de 4 mA) | FALHA ELETRICA |
| G2–G6 | correntes entre 4 e 20 mA | percentual e estado normais |
| G7 | corrente 20,8 mA (acima de 20 mA) | FALHA ELETRICA |


# Adicional 1 — filtragem por média móvel

Sketch separado (não mexe no CSV obrigatório) que suaviza a leitura do potenciômetro com a média das últimas 5 amostras.

## Como testar
1. Rode o sketch no Wokwi e observe `bruto` e `filtrado` no Monitor Serial.
2. Gire o potenciômetro rapidamente e compare as duas colunas — `filtrado` muda mais devagar.
3. Simule um pico isolado (ex.: gire rápido para um valor bem diferente por um instante e volte) e veja o quanto ele é amortecido.

## Sobre o atraso
Cada saída é a média das 5 leituras mais recentes. Numa mudança real do processo, a janela ainda carrega amostras antigas e só reflete o novo valor por completo depois de 5 ciclos (a 500 ms por ciclo, ~2,5 s de atraso). Isso é o preço de suavizar ruído: janela maior filtra mais, mas responde mais devagar.

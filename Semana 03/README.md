
# TP03 — Sinais Analógicos e Digitais

Projeto Wokwi (Arduino Uno) que evolui a estação do TP02: adquire uma entrada discreta (botão) e uma analógica (potenciômetro), escalona o valor bruto para percentual e grandeza de engenharia (0–100 °C), classifica o estado do processo e registra cada amostra em CSV pelo Monitor Serial.

## Objetivo
- Ler o botão (digital) e o potenciômetro (analógico via ADC de 10 bits).
- Converter o valor bruto (0–1023) em percentual (0–100%) e em temperatura simulada (0–100 °C).
- Classificar o estado: **NORMAL**, **ATENÇÃO**, **PERIGO** ou **FALHA**.
- Acender o LED **somente** em PERIGO.
- Registrar tudo no formato CSV para depois montar uma planilha com gráfico de tendência.

## Classificação dos sinais

| Elemento | Direção | Natureza | Papel |
|---|---|---|---|
| Pushbutton (D2) | Entrada | Discreta | comando/estado |
| Potenciômetro (A0) | Entrada | Analógica → ADC | variável simulada |
| LED (D8) | Saída | Discreta | sinalização de PERIGO |
| Percentual / tempC | Interno | Numérico | variável derivada em software |

## Tabela de E/S

| Tag | Endereço | Tipo | Faixa/estado | Função |
|---|---|---|---|---|
| BTN_COMANDO | D2 | entrada discreta | HIGH/LOW | INPUT_PULLUP; pressionado = LOW |
| POT_BRUTO | A0 | entrada analógica | 0–1023 | simula a variável de processo |
| LED_ALARME | D8 | saída discreta | OFF/ON | acende somente em PERIGO |
| NIVEL_PCT | memória | variável interna | 0–100% | percentual normalizado do ADC |
| TEMP_SIM_C | memória | variável interna | 0–100 °C | grandeza de engenharia simulada |

Ligações: botão entre D2 e GND (INPUT_PULLUP); potenciômetro em 5V/GND/A0; D8 → resistor 220 Ω → ânodo do LED → cátodo no GND.

## Aquisição, escalonamento e classificação

```
pct   = 100,0 * bruto / 1023,0
tempC = pct                      (mesma faixa 0-100, por isso coincidem)
mA    = 4 + 16 * pct / 100       (equivalente 4-20 mA, usado nos adicionais)
V     = 10 * pct / 100           (equivalente 0-10 V, usado nos adicionais)
```

A função `classificar()` (em [classificacao.h](classificacao.h)) decide nesta ordem de prioridade:
1. `pct < 0` ou `pct > 100` → **FALHA**
2. `pct >= 85` → **PERIGO**
3. `pct >= 70` → **ATENÇÃO**
4. caso contrário → **NORMAL**

Em operação normal o `analogRead()` só produz 0–1023 (nunca gera FALHA sozinho); os casos de FALHA são testados injetando valores de percentual diretamente na função `classificar()`.

## Formato dos dados (CSV pelo Monitor Serial)
A 9600 baud, cabeçalho impresso uma vez e uma linha a cada 500 ms:

```
amostra,botao,bruto,pct,tempC,estado
```

`botao` vale 1 quando pressionado e 0 quando liberado — ele aparece no registro mas não muda o estado nem o LED.

## Como reproduzir
1. Abra [wokwi.com](https://wokwi.com) e crie um novo projeto Arduino Uno.
2. Cole `sketch.ino` e `classificacao.h` no projeto (mesma pasta/aba) e importe `diagram.json` (ou monte o circuito manualmente com a tabela de E/S acima).
3. Inicie a simulação, abra o Monitor Serial em 9600 baud e gire o potenciômetro.
4. Teste os valores próximos das transições: 716/717 (NORMAL→ATENÇÃO) e 869/870 (ATENÇÃO→PERIGO).
5. Pressione o botão e confirme que só a coluna `botao` muda.
6. Copie algumas linhas do Monitor Serial para uma planilha (Google Sheets), recrie as fórmulas de escalonamento e monte um gráfico de tendência (amostra x tempC).
7. Preencha [testes/casos-de-teste.md](testes/casos-de-teste.md) com os resultados observados e salve capturas em `evidencias/`.

## Exercícios adicionais

**1. Filtragem por média móvel** — sketch separado em [adicionais/media-movel/](adicionais/media-movel/sketch.ino), que suaviza o `bruto` com a média das últimas 5 amostras. Reduz ruído, mas atrasa a resposta (~2,5 s com ciclo de 500 ms).

**2. Cálculo inverso** — a partir de uma temperatura desejada, calcule o sinal equivalente: `mA = 4 + 16*tempC/100` e `V = 10*tempC/100`. Teste 0, 25, 50, 75 e 100 °C → deve dar 4/8/12/16/20 mA e 0/2,5/5/7,5/10 V. Aplicando o cálculo direto de volta sobre esses valores deve-se recuperar a temperatura original.

**3. Diagnóstico elétrico 4–20 mA** — o limite de falha é a própria faixa do laço: corrente abaixo de 4 mA ou acima de 20 mA é **FALHA ELÉTRICA**, calculada **sem** limitar o percentual antes (se truncássemos o valor, 3,2 mA viraria 0% — indistinguível de uma medição legítima no fundo de escala). Por isso a prioridade é sempre falha → perigo → atenção → normal.

Essas três ideias podem ser reproduzidas em uma planilha (Google Sheets): uma aba com a média móvel, outra com o cálculo inverso e outra com o diagnóstico 4–20 mA, usando as fórmulas acima.

## Limitações
A simulação no Wokwi comprova o comportamento lógico do circuito modelado, mas não comprova tolerância real de resistores, ruído eletromagnético, aterramento, corrente física de um laço 4–20 mA, precisão metrológica ou segurança funcional de um sensor real. Corrente e tensão industriais aqui são apenas cálculos equivalentes, não sinais fisicamente gerados.

## Estrutura do projeto
```
TP03 - Sinais Analógicos e Digitais/
├── README.md              (este arquivo)
├── sketch.ino              (programa principal)
├── classificacao.h         (função de classificação dos estados)
├── diagram.json            (circuito Wokwi)
├── libraries.txt
├── testes/
│   └── casos-de-teste.md
├── evidencias/
│   └── README.md
└── adicionais/
    └── media-movel/
        ├── sketch.ino
        └── README.md
```

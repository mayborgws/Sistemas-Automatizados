
# TP02 - Processos, Sensores e Transdutores

Projeto Wokwi (Arduino Uno) da atividade obrigatória da Semana 2: uma **estação de monitoramento simulada** com sensor digital, entrada analógica, sensor de temperatura e sinalização.

## Objetivo
Construir um protótipo que:
- trata um botão como sensor digital;
- lê um potenciômetro como variável analógica;
- lê a temperatura de um DHT22 (simulado);
- classifica o estado do processo em **NORMAL**, **ATENÇÃO**, **ALARME** ou **FALHA DE SENSOR**.

## Componentes e papéis

| Componente | Pino | Papel didático | Equivalente industrial |
|---|---|---|---|
| Pushbutton | D2 (INPUT_PULLUP) | Sensor digital | Fim de curso / pressostato |
| LED + resistor 220 Ω | D8 (OUTPUT) | Atuador/sinalizador | Sinaleiro ou relé |
| Potenciômetro | A0 | Entrada analógica variável | Transmissor analógico |
| DHT22 | D4 (dados) | Temperatura simulada | RTD/termopar + transmissor |
| Arduino Uno | — | Controlador | CLP/controlador embarcado |

## Lógica de decisão
Prioridade: **falha de sensor > alarme > atenção > normal**.

| Variável | Normal | Atenção | Alarme/Falha |
|---|---|---|---|
| Potenciômetro | 0–399 | 400–749 | 750–1023 |
| Temperatura | < 30 °C | 30 a < 40 °C | ≥ 40 °C |
| DHT inválido | — | — | FALHA DE SENSOR |
| Botão | Liberado | — | Pressionado aciona o LED |

## Estrutura do projeto

```
TP02 - Processos e Sensores/
├── README.md          (este arquivo)
├── diagram.json        (circuito Wokwi)
├── libraries.txt        (bibliotecas usadas)
├── sketch.ino           (código Arduino)
├── evidencias/          (capturas de tela da simulação rodando)
└── testes/              (casos de teste e resultados)
```

## Como executar
1. Acesse [wokwi.com](https://wokwi.com) e crie um novo projeto Arduino Uno.
2. Cole o conteúdo de `sketch.ino` no editor de código.
3. Importe/cole o conteúdo de `diagram.json` no editor de diagrama (ou monte o circuito manualmente seguindo a tabela de pinos acima).
4. Em **Library Manager**, adicione as bibliotecas listadas em `libraries.txt`.
5. Clique em **Start Simulation** e observe o Monitor Serial.
6. Salve capturas de tela em `evidencias/` e preencha os resultados em `testes/casos-de-teste.md`.

## Limitação da simulação
O circuito demonstra o comportamento funcional (lógica de leitura, classificação e sinalização), mas não comprova alcance, ruído industrial, calibração, compatibilidade eletromagnética ou segurança funcional de sensores reais.

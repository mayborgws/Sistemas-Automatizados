# 🚪 Porta Automática com Sensor de Presença

## 📌 Objetivo

Desenvolver um sistema automatizado para controlar a abertura e o fechamento de uma porta, como a entrada de um prédio, utilizando sensores de presença.

O sistema deve abrir automaticamente quando detectar uma pessoa, permanecer aberto pelo tempo necessário e realizar o fechamento com segurança, evitando prender pessoas ou comprometer situações de emergência.

## ⚙️ Classificação do Sistema

| Critério | Classificação |
|---|---|
| **Grau de automação** | Automático, com parada de emergência manual |
| **Tipo de automação** | Programável |
| **Parâmetro configurável** | Tempo de espera com a porta aberta |

## 🧩 Elementos do Sistema

| Elemento | Identificação | Função |
|---|---|---|
| Planta | Porta de correr/giratória | Estrutura física controlada pelo sistema |
| Sensores | Presença (PIR/fotocélula) | Detectar a presença de pessoas |
| Sensores | Fim de curso aberto | Identificar quando a porta está totalmente aberta |
| Sensores | Fim de curso fechado | Identificar quando a porta está totalmente fechada |
| Segurança | Botão de emergência | Interromper o funcionamento em situações de risco |
| Controlador | Lógica booleana | Processar as entradas e determinar as ações |
| Atuador | Motor de abertura/fechamento | Movimentar a porta |
| Perturbações | Pessoa parada ou objeto obstruindo a passagem | Podem impedir o fechamento seguro |

## 🔄 Funcionamento do Sistema

O funcionamento é baseado na leitura dos sensores e no processamento das condições pelo controlador.

### 1. Entradas

| Entrada | Descrição |
|---|---|
| Presença | Pessoa detectada ou não detectada |
| Fim de curso aberto | Indica se a porta atingiu a posição totalmente aberta |
| Fim de curso fechado | Indica se a porta atingiu a posição totalmente fechada |
| Emergência | Indica se o botão de emergência está acionado ou liberado |

### 2. Processamento

O controlador executa as seguintes condições:

- **Abrir:** quando houver presença detectada e a emergência não estiver acionada.
- **Manter aberta:** enquanto houver presença na área de passagem.
- **Fechar:** após um tempo configurado sem detecção de presença, desde que não exista uma condição de emergência.
- **Emergência:** interromper o movimento do motor e manter ou forçar a porta para a posição aberta, conforme a lógica de segurança.

### 3. Saídas

| Saída | Função |
|---|---|
| Motor – Abrir | Acionar a abertura da porta |
| Motor – Fechar | Acionar o fechamento da porta |
| Motor – Parado | Interromper o movimento |
| Indicação de estado | Informar se a porta está aberta, fechando, fechada ou em emergência |

## 🏗️ Diagrama Funcional

O sistema recebe os sinais dos sensores, processa as informações no controlador e envia comandos para o motor da porta.



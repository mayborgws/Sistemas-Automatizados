# Semana 05 - Grafcet e SFC

Atividades da Semana 5 sobre modelagem de sistemas sequenciais com GRAFCET
(IEC 60848) e sua relação com o SFC (IEC 61131-3). O objetivo é identificar
etapas, ações, transições e receptividades de quatro processos sequenciais
e registrar um percurso manual (simulação "na mão") de um deles.

## Objetivo

- Reconhecer os elementos gráficos do GRAFCET (etapa, etapa inicial, ação,
  transição, receptividade, divergência/convergência em seleção).
- Modelar em diagrams.net o ciclo de um processo de mistura (identificação
  dos elementos).
- Modelar o semáforo com temporizações obrigatórias (8s / 10s / 3s).
- Modelar, como atividades adicionais, uma porta automática com parada de
  emergência e uma esteira separadora de peças com desvio exclusivo.
- Fazer o percurso manual (passo a passo) do semáforo, preenchendo a tabela
  de marcação ativa / entradas / transição / nova marcação.

## Onde encontrar cada coisa

| Arquivo | Conteúdo |
| --- | --- |
| `fluxos-sequenciais.drawio` | Diagrama único (5 páginas) com os 4 GRAFCETs e a tabela do percurso manual |
| `testes/cenarios-de-teste.md` | Cenários de simulação (normais, de fronteira e de falha) para cada processo |
| `evidencias/README.md` | Lista de prints a capturar no diagrams.net para comprovar a execução |

O arquivo `.drawio` é texto puro (XML do diagrams.net) e pode ser aberto
direto em [app.diagrams.net](https://app.diagrams.net) usando **Arquivo >
Abrir de > Dispositivo**. Cada página representa uma atividade:

1. **Processo de mistura** - identificação dos elementos do GRAFCET.
2. **Semáforo** - exercício obrigatório, com temporizações fixas.
3. **Porta automática** - atividade adicional, com tratamento de emergência.
4. **Esteira separadora** - atividade adicional, com seleção exclusiva A/B.
5. **Percurso manual** - tabela passo a passo do semáforo.

## Convenção gráfica usada

- **Etapa**: retângulo azul. A etapa inicial é verde, com borda mais
  grossa, e o texto já indica "(inicial)".
- **Etapa de falha/alternativa**: retângulo vermelho, representando um
  estado de exceção (falha de processo, emergência, etc.).
- **Ação associada à etapa**: retângulo amarelo ligado à etapa por uma
  linha simples, sem seta (não é uma transição).
- **Transição**: a receptividade (condição lógica) fica escrita como
  rótulo da própria linha que liga duas etapas.
  - Linhas que avançam no ciclo normal **não têm seta**.
  - Linhas que **retornam** a uma etapa anterior (reinício de ciclo,
    recuperação de falha, etc.) têm seta, conforme a notação usual do
    GRAFCET para arcos de retorno.
- **Temporização**: segue o padrão `Ns/Xk`, lido como "N segundos desde que
  a etapa k está ativa". Ex.: `8s/X0` = 8 segundos com a etapa 0 ativa.
- Os operadores lógicos usados são `∧` (E), `∨` (OU) e `¬` (negação); `·`
  indica concatenação de ações na mesma etapa.

## Variáveis por atividade

### 1) Processo de mistura (identificação dos elementos)

| Tipo | Tag | Significado |
| --- | --- | --- |
| Entrada | `CMD_LIGA` | Botão de partida do ciclo |
| Entrada | `NV_MIN` | Sensor de nível mínimo (tanque vazio/drenado) |
| Entrada | `NV_MAX` | Sensor de nível máximo (tanque cheio) |
| Entrada | `REARME` | Botão de rearme após falha |
| Saída | `LUZ_PRONTO` | Sinaliza sistema pronto para novo ciclo |
| Saída | `VLV_ENTRADA` | Válvula de entrada de líquido |
| Saída | `MOT_MISTURA` | Motor do agitador |
| Saída | `VLV_SAIDA` | Válvula de dreno |
| Saída | `SIRENE` | Alarme sonoro de falha |

Ciclo esperado: `AGUARDANDO -> ENCHENDO -> MISTURANDO -> DRENANDO ->
AGUARDANDO`, com desvio para `FALHA` caso o enchimento não atinja o nível
máximo dentro do tempo esperado.

### 2) Semáforo (obrigatório)

| Tipo | Tag | Significado |
| --- | --- | --- |
| Saída | `VERMELHO` | Lâmpada vermelha |
| Saída | `VERDE` | Lâmpada verde |
| Saída | `AMARELO` | Lâmpada amarela |

Ciclo fixo definido pelo enunciado: `VERMELHO` por 8 s, `VERDE` por 10 s,
`AMARELO` por 3 s, retornando a `VERMELHO`.

### 3) Porta automática (adicional)

| Tipo | Tag | Significado |
| --- | --- | --- |
| Entrada | `PRESENCA` | Sensor de presença na soleira |
| Entrada | `FC_ABERTA` | Fim de curso - porta totalmente aberta |
| Entrada | `FC_FECHADA` | Fim de curso - porta totalmente fechada |
| Entrada | `EMERGENCIA` | Botão/sensor de emergência |
| Entrada | `RESET` | Rearme após emergência |
| Saída | `ABRIR_PORTA` | Motor no sentido de abertura |
| Saída | `FECHAR_PORTA` | Motor no sentido de fechamento |
| Saída | `LUZ_ALERTA` | Sinalização de emergência ativa |

A emergência é dominante: de qualquer etapa do ciclo normal o sistema vai
direto para `SEGURO`, desligando os motores e acendendo `LUZ_ALERTA`, só
retornando ao ciclo (em `FECHANDO`) após `RESET`.

### 4) Esteira separadora (adicional)

| Tipo | Tag | Significado |
| --- | --- | --- |
| Entrada | `SENSOR_PECA` | Detecta chegada de uma peça |
| Entrada | `LEITURA_A` | Leitor identifica peça tipo A |
| Entrada | `LEITURA_B` | Leitor identifica peça tipo B |
| Entrada | `FDC_IDA_A` / `FDC_VOLTA_A` | Fins de curso do desviador A (avanço/retorno) |
| Entrada | `FDC_IDA_B` / `FDC_VOLTA_B` | Fins de curso do desviador B (avanço/retorno) |
| Entrada | `REARME` | Rearme após falha de leitura |
| Saída | `MOTOR_ESTEIRA` | Motor da esteira |
| Saída | `SOL_A` / `SOL_B` | Solenoides dos desviadores A e B |
| Saída | `SIRENE_FALHA` | Alarme de leitura inválida |

A seleção entre os caminhos A e B é mutuamente exclusiva: se os dois
sensores de leitura indicarem a peça ao mesmo tempo, ou se nenhum indicar
dentro do tempo esperado, o sistema vai para `FALHA` em vez de acionar
qualquer desviador.

### 5) Percurso manual

Usa as mesmas tags do semáforo (`E0`/`E1`/`E2` como apelido das etapas
`VERMELHO`/`VERDE`/`AMARELO`) para simular manualmente, passo a passo, como
a marcação ativa muda ao longo do tempo. Ver a última página do `.drawio`
e a tabela espelhada em `testes/cenarios-de-teste.md`.

## Hipóteses assumidas

- Os tempos do processo de mistura (30 s de mistura, 90 s de tempo máximo
  de enchimento) e da esteira (0,5 s de leitura, 2 s de tempo máximo sem
  leitura, 0,3 s de confirmação) não vêm do enunciado - foram escolhidos
  como valores plausíveis só para fins didáticos, já que o documento pede
  apenas a identificação dos elementos nesses dois casos.
- Os tempos do semáforo (8 s / 10 s / 3 s) e as tags da porta automática
  (`PRESENCA`, `FC_ABERTA`, `FC_FECHADA`, `EMERGENCIA`, `RESET`) vêm
  diretamente do enunciado da atividade e foram mantidos como pedido.
- Considerou-se que `EMERGENCIA` e `LEITURA_A ∧ LEITURA_B` (leitura
  ambígua) são condições que nunca ocorrem ao mesmo tempo que o rearme.

## Como reproduzir

1. Abra `fluxos-sequenciais.drawio` em [app.diagrams.net](https://app.diagrams.net).
2. Navegue pelas 5 páginas (abas na parte inferior da tela).
3. Para alterar algo, edite o texto das etapas/ações/transições diretamente
   na caixa (duplo clique) - as cores seguem a convenção descrita acima.
4. Para simular manualmente, siga os cenários de
   `testes/cenarios-de-teste.md` marcando no papel (ou em uma cópia do
   diagrama) qual etapa fica ativa a cada evento.

## Limitações

- O diagrama não é executável; trata-se de uma representação gráfica para
  fins de estudo, não de uma simulação automática como nas atividades com
  Wokwi (TP02/TP03).
- Falhas simultâneas (ex.: `NV_MIN` e `NV_MAX` ativos ao mesmo tempo) não
  foram tratadas - assume-se instrumentação coerente.
- O SFC (IEC 61131-3) não foi implementado em nenhum software de CLP nesta
  atividade; a relação GRAFCET/SFC é discutida apenas conceitualmente no
  material de apoio da disciplina.

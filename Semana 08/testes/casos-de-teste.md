## 08. Casos de Teste — Supervisório e Interface HMI

Esta etapa valida a interface de supervisão (HMI), considerando a visualização das variáveis do processo, o gerenciamento de alarmes, a comunicação com o CLP, a confirmação de comandos críticos e a navegação entre telas.

### 08.1. Testes funcionais

| ID | Cenário | Tela / Estado | Estímulo / Ação | Resultado esperado | Resultado obtido | Situação |
|---|---|---|---|---|---|---|
| T01 | Condição normal | Processo (Normal) | LT_101_PV = 66% (58%..74%); QUAL = GOOD; COMM_PLC = 1 | Exibe 66% GOOD, P-101 RUN, modo AUTO, sem alarmes e comandos habilitados | Exibe 66% GOOD e comandos disponíveis | PASSA |
| T02 | Atenção nível alto H | Processo / Alarmes | LT_101_PV sobe para 78% (>= 75%); QUAL = GOOD | Alarme A01 (Nível alto R-101, Prioridade Média) visível com orientação de verificar vazão | Alarme A01 listado e destacado | PASSA |
| T03 | Alarme crítico HH | Processo (Alarme HH) | LT_101_PV sobe para 92% (>= 90%); QUAL = GOOD | Alarme A02 (HH Nível Alto - Não Reconhecido, Prioridade Alta) em vermelho + texto + ícone | Alarme A02 ativo e visível sem ocultar o PV 92% | PASSA |
| T04 | Falha de comunicação | Processo (Falha) | COMM_PLC = 0 (LT_101_QUAL = BAD) | Substitui PV por `---`, P-101 como `UNKNOWN`, exibe banner de falha e bloqueia comandos remotos | PV exibido como `---` e botões bloqueados | PASSA |
| T05 | Confirmação de comando crítico | Processo → Modal | Operador clica em "Parar P-101" em modo REMOTO/GOOD | Abre modal específico "Confirmar parada da P-101?" com consequência; após confirmar, separa "Solicitação enviada" de "P101_RUN = 0" | Modal exibido e estados CMD/RUN separados | PASSA |

### 08.2. Teste de navegação

| ID | Cenário | Tela / Estado | Estímulo / Ação | Resultado esperado | Resultado obtido | Situação |
|---|---|---|---|---|---|---|
| P01 | Navegação geral | Processo → Alarmes → Manutenção | Clicar nos links da barra superior no modo Present | Navega entre as três telas e retorna a Processo em um clique, sem becos sem saída | Navegação bidirecional funcional | PASSA |

### 08.3. Critérios de validação

| ID | Critério |
|---|---|
| T01 | Valor, unidade, qualidade, modo e retornos visíveis no mesmo contexto |
| T02 | Alarme não depende apenas de cor e possui ação recomendada |
| T03 | Redundância visual (cor + texto) e valor do processo preservado |
| T04 | Não exibe falso valor atual nem permite comando sem comunicação |
| T05 | Previne acionamento acidental e distingue solicitação de retorno real |
| P01 | Todos os caminhos possuem ida e retorno previsíveis |

### 08.4. Resultado dos testes

Os seis cenários foram classificados como **PASSA**, contemplando os principais recursos da interface supervisória:

- **Monitoramento do processo:** exibição de variáveis, unidades, qualidade dos dados e estado dos equipamentos.
- **Gerenciamento de alarmes:** identificação de condições de atenção e situações críticas, com indicação de prioridade e orientação ao operador.
- **Tratamento de falhas de comunicação:** indicação de dados indisponíveis e bloqueio de comandos remotos.
- **Segurança operacional:** confirmação de comandos críticos e diferenciação entre solicitação enviada e retorno efetivo do equipamento.
- **Navegação:** acesso e retorno entre as telas de Processo, Alarmes e Manutenção.

A validação demonstra o comportamento esperado da interface nos cenários simulados, considerando clareza das informações, identificação de falhas e prevenção de comandos acidentais.

# TP04 — Sistemas Discretos e Lógica Combinacional

Modelagem de requisitos binários por meio de expressões booleanas, validação com tabelas-verdade e implementação em duas representações equivalentes: **portas lógicas (CircuitVerse)** e **Ladder (PLC Simulator Online)**.

Simulação em Diagrama Ladder (PLC Simulator Online): [Acessar Diagrama no PLC Simulator Online
](https://app.plcsimulator.online/z2xooSzKiKEqykWJ5J0R)
> **Convenção:** lógica positiva — `1` representa a condição declarada como presente. Exemplo: `E = 1` significa emergência acionada.

## 🎯 Objetivos

- Construir expressões booleanas a partir de requisitos em linguagem natural.
- Validar as expressões por meio de tabelas-verdade completas (`2ⁿ` combinações).
- Implementar permissivos, alarmes, intertravamentos e emergência prioritária.
- Reproduzir a mesma lógica em portas lógicas e Ladder.
- Comparar os resultados obtidos nas duas ferramentas.

## 🔤 Variáveis do Sistema

| Variáveis | Significado |
|---|---|
| `S`, `G`, `E`, `M` | START pressionado; proteção fechada; emergência acionada; motor autorizado |
| `T`, `P`, `MNT`, `AL` | Temperatura alta; pressão alta; manutenção ativa; alarme condicionado |
| `CA`, `CB`, `MA`, `MB` | Comandos e autorizações dos motores A e B (intertravamento) |
| `SENS_A`, `SENS_B`, `D_XOR` | Sensores redundantes e divergência detectada |
| `D`, `G`, `F`, `V` | Demanda de ventilação; porta fechada; falha; ventilação autorizada |
| `MA_ARB`, `MB_ARB` | Autorizações A/B na arbitragem com prioridade fixa para A |

## 🧠 Expressões Booleanas

O projeto contempla sete funções lógicas, desenvolvidas a partir de diferentes requisitos de automação.

### 1. Partida do motor

**Expressão:**

`M = S · G · ¬E`

Autoriza a partida do motor somente quando o botão START estiver pressionado, a proteção estiver fechada e a emergência não estiver acionada.

### 2. Alarme condicionado

**Expressão:**

`AL = (T + P) · ¬MNT`

Aciona o alarme quando houver temperatura alta ou pressão alta, desde que a manutenção não esteja ativa.

### 3. Intertravamento entre motores

**Expressões:**

`MA = CA · ¬MB`

`MB = CB · ¬MA`

Impede que os motores A e B funcionem simultaneamente, permitindo a ativação de um motor somente quando o outro estiver desligado.

### 4. Emergência prioritária

A condição de emergência é aplicada às autorizações de funcionamento.

`¬E`

Quando `E = 1`, todas as saídas de movimento devem assumir valor `0`, priorizando a interrupção do funcionamento.

### 5. Detecção de divergência (XOR)

**Expressão:**

`D_XOR = (SENS_A · ¬SENS_B) + (¬SENS_A · SENS_B)`

Identifica divergências entre dois sensores redundantes, indicando quando suas leituras apresentam valores diferentes.

### 6. Ventilação permissiva

**Expressão:**

`V = D · G · ¬F · ¬E`

Autoriza a ventilação somente quando houver demanda, a porta estiver fechada, não existir falha e a emergência não estiver acionada.

### 7. Arbitragem com prioridade fixa para o motor A

**Expressões:**

`MA_ARB = CA · ¬E`

`MB_ARB = CB · ¬CA · ¬E`

Define prioridade fixa para o motor A. Quando os dois comandos forem solicitados simultaneamente, somente o motor A será autorizado.

## 🛠️ Ferramentas Utilizadas

| Ferramenta | Aplicação |
|---|---|
| [CircuitVerse](https://circuitverse.org/) | Montagem e simulação dos circuitos com portas lógicas |
| [PLC Simulator Online](https://app.plcsimulator.online/) | Implementação e simulação das expressões em Ladder |

## 📂 Estrutura do Projeto

```text
TP04 - Lógica Combinacional/
│
├── README.md
│
├── testes/
│   └── casos-de-teste.md
│
├── circuitverse/
│   └── README.md
│
├── plc-simulator/
│   └── README.md
│
└── evidencias/
    └── README.md
```

| Diretório | Conteúdo |
|---|---|
| `testes/` | Tabelas-verdade e casos de teste das sete funções |
| `circuitverse/` | Orientações para montagem dos circuitos no CircuitVerse |
| `plc-simulator/` | Orientações para implementação dos rungs equivalentes em Ladder |
| `evidencias/` | Capturas de tela e registros das simulações |

## ▶️ Como Reproduzir

1. Acesse o [CircuitVerse](https://circuitverse.org/) e siga as instruções de `circuitverse/README.md` para montar os sete circuitos, cada um em uma aba ou projeto.
2. Acesse o [PLC Simulator Online](https://app.plcsimulator.online/) e siga as instruções de `plc-simulator/README.md` para implementar os rungs equivalentes em Ladder.
3. Consulte `testes/casos-de-teste.md` e percorra todas as combinações de entradas de cada função.
4. Compare os resultados obtidos nas duas ferramentas com os valores esperados nas tabelas-verdade.
5. Registre capturas de tela das saídas relevantes no diretório `evidencias/`.
6. Preencha a coluna **Obtido** nas tabelas de teste, documentando os resultados das simulações.

## ⚠️ Limitações do Protótipo

As implementações em portas lógicas e Ladder demonstram a **equivalência lógica** das expressões, mas não certificam funções de segurança, componentes físicos, instalações elétricas, arquiteturas redundantes ou níveis de desempenho exigidos por normas técnicas.

O intertravamento apresentado no item 3 possui uma limitação: quando os dois comandos são recebidos simultaneamente, o resultado pode depender da ordem de varredura do controlador. Por isso, o item 7 apresenta uma alternativa com arbitragem de prioridade fixa para o motor A, eliminando essa ambiguidade na lógica de autorização.

O XOR utilizado no item 5 identifica divergências entre os sensores, mas não determina qual deles está correto nem corrige as leituras. Ambos podem apresentar falhas semelhantes e fornecer valores iguais, mesmo estando incorretos.

## 📌 Considerações Finais

O TP04 permite aplicar conceitos de sistemas discretos e lógica combinacional na resolução de problemas de automação.

A implementação das expressões booleanas em CircuitVerse e Ladder possibilita comparar duas representações da mesma lógica, utilizando tabelas-verdade para validar os resultados e identificar possíveis limitações.

**Conceitos abordados:** Lógica Booleana • Portas Lógicas • Tabelas-Verdade • Ladder • Intertravamento • Temporização • Permissivos • Sistemas de Automação

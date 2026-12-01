# TP04 — Sistemas Discretos e Lógica Combinacional

Modelagem de requisitos binários por meio de expressões booleanas, validação com tabelas-verdade e implementação em duas representações equivalentes: **portas lógicas (CircuitVerse)** e **Ladder (PLC Simulator Online)**.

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
| `S`, `G`, `E`, `M` | START

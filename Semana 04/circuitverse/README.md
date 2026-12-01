
# CircuitVerse — como montar os 7 circuitos

Acesse [circuitverse.org](https://circuitverse.org), crie um projeto novo e faça uma aba/circuito para cada item abaixo (ou sete projetos separados, como preferir).

1. **Portas básicas** — um AND, um OR e um NOT isolados, cada um com suas entradas e um LED de saída, para validar o comportamento antes de montar o resto.
2. **Partida** — entradas `S`, `G`, `E`; `E` passa por um NOT; `S`, `G` e `¬E` entram em um AND (3 entradas, ou dois AND em cascata); saída `M` no LED.
3. **Alarme** — entradas `T`, `P`, `MNT`; `T` e `P` em um OR; `MNT` em um NOT; os dois resultados em um AND; saída `AL`.
4. **Intertravamento** — entradas `CA`, `CB`; saída de `MA` realimentada (negada) na entrada do AND de `MB`, e vice-versa; saídas `MA` e `MB`.
5. **Emergência** — reaproveite os circuitos 2 e 4 adicionando `¬E` em cada AND final; saída extra `AL_E = E` direto num LED.
6. **Adicional 1 (XOR)** — entradas `SENS_A`, `SENS_B` numa porta XOR; saída `D_XOR`.
7. **Adicional 2 (ventilação)** — entradas `D`, `G`, `F`, `E`; `F` e `E` passam por NOT; os quatro termos num AND de 4 entradas (ou em cascata); saída `V`.
8. **Adicional 3 (arbitragem)** — entradas `CA`, `CB`, `E`; `MA_ARB = CA·¬E`; `MB_ARB = CB·¬CA·¬E` (precisa de um NOT extra para `¬CA`).

Nomeie todas as entradas e saídas com os mesmos nomes da tabela de variáveis do [README principal](../README.md) — isso facilita comparar com o Ladder depois.

Depois de montar, salve o projeto e exporte/anote o link público (Project → Share/Export) para registrar no README.

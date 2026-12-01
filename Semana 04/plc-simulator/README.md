
# PLC Simulator Online — como montar o Ladder equivalente

Acesse [app.plcsimulator.online](https://app.plcsimulator.online), crie um diagrama novo e monte um rung para cada expressão. Lembre-se: **contatos em série = AND**, **ramos em paralelo = OR**, **contato normalmente fechado/negado = NOT**, **bobina = saída**.

| Rung | Lógica | Contatos | Bobina |
|---|---|---|---|
| R1 | Partida | `S` em série com `G` em série com `E` (negado) | `M` |
| R2 | Alarme | (`T` em paralelo com `P`) em série com `MNT` (negado) | `AL` |
| R3 | Intertravamento A | `CA` em série com `MB` (negado) | `MA` |
| R4 | Intertravamento B | `CB` em série com `MA` (negado) | `MB` |
| R5 | Emergência | `E` direto | `AL_E` |
| R6 | XOR sensores | (`SENS_A` série `¬SENS_B`) em paralelo com (`¬SENS_A` série `SENS_B`) | `D_XOR` |
| R7 | Ventilação | `D` série `G` série `F`(negado) série `E`(negado) | `V` |
| R8 | Arbitragem A | `CA` série `E`(negado) | `MA_ARB` |
| R9 | Arbitragem B | `CB` série `CA`(negado) série `E`(negado) | `MB_ARB` |

Importante: em R3/R4 avalie **R3 antes de R4** no mesmo ciclo de varredura (ordem dos rungs de cima para baixo) — isso é o que gera o comportamento de "quem pede primeiro, liga primeiro" quando os dois comandos chegam juntos. Se quiser eliminar essa dependência da ordem, use a arbitragem (R8/R9) no lugar.

Depois de montar, coloque o simulador em modo de execução, altere as variáveis de entrada e confira as bobinas. Anote o link compartilhável do projeto (se a ferramenta oferecer) para registrar no README.

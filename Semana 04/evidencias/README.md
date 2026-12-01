
# Evidências

Salve aqui as capturas de tela que comprovam a execução, por exemplo:

- `cv-01-portas.png` a `cv-08-arbitragem.png` — um print de cada circuito no CircuitVerse, mostrando entradas e saída.
- `plc-partida.png` — Ladder com S=1, G=1, E=0 energizando somente M.
- `plc-emergencia.png` — Ladder com E=1 bloqueando M, MA, MB, MA_ARB, MB_ARB e com AL_E aceso.
- `cv-intertravamento-conflito.png` — CA=CB=1 mostrando o resultado da política escolhida (I4 da tabela de testes).
- `cv-ventilacao-emergencia.png` — D=1, G=1, F=0, E=1 → V=0.

Essas imagens complementam [testes/casos-de-teste.md](../testes/casos-de-teste.md) como prova de que os circuitos foram realmente executados.

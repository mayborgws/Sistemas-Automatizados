## 09. Casos de Teste — Infraestrutura e Comunicação de Rede Industrial

Esta etapa valida a arquitetura de comunicação industrial, considerando a conectividade entre as células, a segmentação da rede, o endereçamento IP, a redundância do backbone, a possibilidade de expansão e a integração de dispositivos legados por Modbus RTU.

### 09.1. Testes de infraestrutura e comunicação

| ID | Cenário | Estado inicial | Estímulo / Ação | Resultado esperado | Resultado obtido | Situação |
|---|---|---|---|---|---|---|
| T01 | Operação nominal completa | Todos os enlaces ativos e switches energizados | Verificar comunicação SCADA com Célula A e Célula B | Todos os 13 nós previstos alcançáveis, sem perda de pacotes | Inventário e diagrama 100% coincidentes | PASSA |
| T02 | Falha isolada no gateway legado | Operação normal nas 3 zonas | Desconectar gateway GW-B da rede | Somente dispositivos legados (CTRL-B1/B2) ficam indisponíveis; Célula A continua operando | Isolamento de falha entre zonas confirmado | PASSA |
| T03 | Detecção de IP duplicado | Plano de endereços ativo | Inserir IP 10.20.30.10 duplicado na Célula A | Fórmula CONT.SE sinaliza DUPLICADO e diagnóstico identifica conflito antes da implantação | Conflito detectado e corrigido no plano | PASSA |
| T04 | Rompimento do backbone principal | Operação normal com supervisão ativa | Remover fibra principal (Rota A) entre SW-SUP e SW-A | Controle local da Célula A permanece ativo; Rota B redundante assume comunicação com SCADA | Autonomia local e comutação RSTP validadas | PASSA |
| T05 | Expansão futura de quatro nós | Rede operando com faixa .50-.59 reservada | Adicionar 4 novos dispositivos na Célula A | Novos nós recebem IPs 10.20.30.51 a .54 sem renumerar ativos existentes | Faixa reservada acomoda crescimento previsto | PASSA |
 
### 09.2. Testes de extensões e auditoria

| ID | Cenário | Estado inicial | Estímulo / Ação | Resultado esperado | Resultado obtido | Situação |
|---|---|---|---|---|---|---|
| T06 | Extensão 1 — Segundo escravo Modbus | CTRL-B1 (ID 5) ativo no barramento RS-485 | Integrar CTRL-B2 (ID 6) e recalcular ciclo de consulta | Ciclo total de 3 consultas = 195 ms (243,75 ms com margem de 25%), menor que os 500 ms exigidos | Orçamento temporal dentro do limite | PASSA |
| T07 | Extensão 3 — Auditoria de revisão por pares | Versão inicial submetida à revisão cruzada | Auditar duplicidades, SPOFs e compatibilidade de protocolos | 3 melhorias documentadas e aplicadas no diagrama e planilha | Histórico antes/depois registrado | PASSA |

### 09.3. Critérios de aceitação

| ID | Critério de aceitação |
|---|---|
| T01 | Todos os ativos localizados e endereçados sem conflito |
| T02 | Segmentação impede propagação de falha serial para o controle PROFINET |
| T03 | Validação automática impede endereços repetidos no segmento |
| T04 | Falha de supervisão não interrompe o controle determinístico local |
| T05 | Plano de endereços suporta expansão sem reconfiguração geral |
| T06 | Adição de segundo dispositivo legado não viola o requisito de tempo do processo |
| T07 | Arquitetura auditável e reproduzível por terceiros |

### 09.4. Resultado dos testes

Os sete cenários foram classificados como **PASSA**, abrangendo os seguintes aspectos da infraestrutura:

- **Conectividade:** comunicação entre o SCADA e as células industriais.
- **Segmentação:** isolamento de falhas no gateway legado.
- **Endereçamento IP:** identificação e correção de endereços duplicados.
- **Redundância:** manutenção do controle local e recuperação da comunicação por rota alternativa.
- **Escalabilidade:** reserva de endereços para inclusão de novos dispositivos.
- **Integração de protocolos:** inclusão de um segundo escravo Modbus RTU e avaliação do tempo de consulta.
- **Auditoria:** registro de melhorias na arquitetura e na documentação.

A validação demonstra que a arquitetura proposta atende aos cenários avaliados de conectividade, disponibilidade, expansão e integração entre protocolos industriais.

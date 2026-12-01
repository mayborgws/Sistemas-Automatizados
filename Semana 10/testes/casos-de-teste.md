## 10. Casos de Teste — Modbus, OPC UA e MQTT (`T01` a `T06`)

Os testes documentais verificam a leitura de registradores Modbus, o tratamento de endereços inválidos, a propagação da qualidade dos dados pelo OPC UA e o controle de mensagens e permissões no MQTT.

| ID | Cenário | Estímulo | Resultado esperado | Obtido documental | Conclusão |
|:---:|---|---|---|---|:---:|
| **T01** | Leitura Modbus Holding Register | Ler referência `40001` com `FC03` (offset `0`) | `SP_NIVEL` retornado e convertido pela escala `0,1%` em unidade `%` | Mapa indica offset `0`, quantidade 1 (ou 3 com `TEMP_REAL`) e escala `0,1%` | Aprovado |
| **T02** | Endereço Modbus inválido | Solicitar offset fora do mapa (ex.: `40099` / offset `98`) | Exceção `02` (`Illegal Data Address`), sem retornar valor zero válido | Caso de exceção e tratamento de erro registrados na planilha | Aprovado |
| **T03** | Falha de origem no OPC UA | Interromper comunicação com servidor Modbus | Tag OPC UA altera `StatusCode` para `Bad/Uncertain` e consumidor rejeita o valor | Regra de propagação de qualidade e `SourceTimestamp` documentada | Aprovado |
| **T04** | Roteamento MQTT por filtro e ACL | Publicar temperatura em `fabrica/linha1/tanque101/temperatura` | HMI (`fabrica/linha1/+/temperatura`) e Histórico recebem; cliente sem ACL não recebe | Casos positivos e negativos validados na aba `Roteamento_Core` | Aprovado |
| **T05** | Mensagem retida (`RETAIN`) | Conectar novo assinante ao tópico de estado atual com `RETAIN=true` | Novo assinante recebe último estado válido com timestamp para avaliar atualidade | Contrato MQTT diferencia estado retido de evento transitório | Aprovado |
| **T06** | Tentativa de publicação não autorizada | Cliente sem permissão tenta publicar em `fabrica/linha1/tanque101/#` | Broker recusa operação via ACL e registra evento de segurança | Matriz de ACL por cliente e controles de zona documentados | Aprovado |

### 10.1. Resultado dos testes

Os seis cenários foram classificados como **Aprovado**, contemplando:

- Leitura e conversão de dados por meio do protocolo Modbus;
- Tratamento de endereços inexistentes com retorno de exceção;
- Propagação de falhas e indicadores de qualidade no OPC UA;
- Distribuição de mensagens MQTT por filtros de tópicos;
- Entrega de mensagens retidas para novos assinantes;
- Controle de acesso por ACL e bloqueio de publicações não autorizadas.

**Observação:** os resultados apresentados são documentais e se baseiam nos mapas, planilhas e contratos de comunicação elaborados. Não representam, isoladamente, testes de interoperabilidade em uma rede industrial real.

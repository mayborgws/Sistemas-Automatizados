## 10. Dicionário de Tags OPC UA

O dicionário de tags define a identificação, o significado, o tipo de dado, as unidades de engenharia, as permissões de acesso e a origem Modbus de cada variável disponibilizada pelo servidor OPC UA.

| NodeId | BrowseName | Descrição | DataType | EngineeringUnits | AccessLevel | UserAccessLevel | Origem Modbus | StatusCode esperado | Política de Timestamp |
|---|---|---|---|---|---|---|---|---|---|
| `ns=2;s=P101.Cmd` | StartCommand | Solicitação remota de partida/parada da bomba P-101 | Boolean | — | CurrentReadWrite | CurrentWrite (Operador autorizado) | `00001/FC05` | Good (Bad se falha Modbus) | SourceTimestamp e ServerTimestamp obrigatórios |
| `ns=2;s=P101.Run` | Running | Retorno real de funcionamento da bomba P-101 | Boolean | — | CurrentRead | CurrentRead | `10001/FC02` | Good (Bad se falha Modbus) | SourceTimestamp obrigatório |
| `ns=2;s=T101.LevelRaw` | LevelRaw | Leitura bruta do transmissor de nível LT-101 | UInt16 | count | CurrentRead | CurrentRead | `30001/FC04` | Good (Bad/Uncertain se fora de faixa) | SourceTimestamp obrigatório |
| `ns=2;s=T101.LevelSP` | LevelSetpoint | Setpoint de nível do tanque T-101 convertido pela escala 0,1% | Double | % | CurrentReadWrite | CurrentReadWrite (Operador/Engenharia) | `40001/FC03/06` | Good (Bad se falha Modbus) | SourceTimestamp e ServerTimestamp obrigatórios |
| `ns=2;s=T101.Temp` | Temperature | Temperatura medida do tanque T-101 | Double | °C | CurrentRead | CurrentRead | `40002-3/FC03` | Good (Bad/Uncertain se falha Modbus ou dado expirado) | SourceTimestamp obrigatório |

### Critérios de qualidade e acesso

- **NodeId:** identificador único da variável no servidor OPC UA.
- **DataType:** tipo de dado utilizado para representar a informação.
- **EngineeringUnits:** unidade de engenharia associada à variável.
- **AccessLevel:** permissões de acesso disponíveis para a tag.
- **UserAccessLevel:** permissões efetivas conforme o perfil do usuário.
- **StatusCode:** indica a qualidade da informação recebida. Valores inválidos ou falhas de comunicação devem ser sinalizados como `Bad` ou `Uncertain`, conforme a condição.
- **Timestamp:** o `SourceTimestamp` registra o momento de origem da informação. O `ServerTimestamp` registra o momento em que o servidor OPC UA processou ou disponibilizou o valor.

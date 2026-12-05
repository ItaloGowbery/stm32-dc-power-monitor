# Pinagem e estados do hardware

## Mapa lógico do STM32F411CEU6 / Black Pill

| Pino | Sinal | Direção/configuração | Polaridade e estado seguro | Observação |
|---|---|---|---|---|
| PA0 | VOUT_ADC | Entrada analógica, sem pull interno | Apenas monitoramento | Divisor 68 kΩ / 10 kΩ; clamps para 3,3 V e GND. |
| PA1 | BTN_MENU | Entrada digital | Ativo em nível baixo | Pull-up externo de 10 kΩ e capacitor de 100 nF; aplicar debounce. |
| PA2 | VIN_ADC | ADC1 canal 2, sem pull interno | Amostra válida após habilitar o canal e aguardar estabilização | U1 pad físico 28 na WeAct V3 de referência. |
| PA3 | VIN_SENSE_EN | Saída push-pull | Inicializar LOW; HIGH habilita a leitura sem ligar o motor | U1 pad físico 29, pull-down externo de 100 kΩ e SEL1 de U4. |
| PB0 | BTN_REARM | Entrada digital | Ativo em nível baixo | Pull-up externo de 10 kΩ e capacitor de 100 nF; rearme somente manual. |
| PB1 | CURRENT_SEL | Entrada digital | SW3 fechado em nível baixo | Pull-up de 10 kΩ. Na proposta do Plano Técnico, fechado seleciona 0,5 A e aberto seleciona 1,5 A. Confirmar pelo log UART no ensaio. |
| PA8 | LOAD_EN | Saída push-pull | Ativo em nível alto; inicializar em LOW imediatamente | Pull-down externo de 100 kΩ no gate de Q2. HIGH liga Q2, que retira a polarização de Q1 e permite o eFuse. |
| PB13 | EFUSE_PG | Entrada digital | HIGH = saída do eFuse confirmada pelo PG | Saída PG open-drain do TPS25947 com pull-up externo de 10 kΩ para 3,3 V. |
| PB6 | I2C1_SCL | AF4, open-drain | Barramento em repouso HIGH | Definir os pull-ups a partir da resistência total do barramento montado. |
| PB7 | I2C1_SDA | AF4, open-drain | Barramento em repouso HIGH | Compartilhado por INA219 e OLED SSD1306. |
| PA9 | USART1_TX | AF7, saída | HIGH em repouso | Conector de diagnóstico J5. |
| PA10 | USART1_RX | AF7, entrada | HIGH em repouso | Conector de diagnóstico J5. |
| PB8 | LED_OK | Saída push-pull | Ativo em nível alto; iniciar LOW | LED verde com resistor de 680 Ω. |
| PB9 | LED_FAULT | Saída push-pull | Ativo em nível alto; iniciar conforme política de autoteste | LED vermelho com resistor de 680 Ω. |
| PB10 | BUZZER_EN | Saída push-pull opcional | Ativo em nível alto; iniciar LOW | O buzzer é opcional. |
| PA13 | SWDIO | SWD | Reservado | Não reutilizar durante o desenvolvimento. |
| PA14 | SWCLK | SWD | Reservado | Não reutilizar durante o desenvolvimento. |
| NRST | RESET | Entrada de reset | Ativo em nível baixo | Disponível no conector SWD J6. |
| PB12 | Reserva | Pino lógico 20 de U1, pad 1 do footprint | Sem conexão na placa | Sem função exigida no firmware atual. |

## Sequência mínima de estados do firmware

| Estado | LOAD_EN | Indicações e condição de transição |
|---|---:|---|
| RESET / SEM USB | LOW por hardware | Q1 mantém EN/UVLO baixo. Reinicie o programa com a autorização da carga bloqueada. |
| SELF_TEST | LOW | Com 3V3 estável, habilitar `VIN_SENSE_EN`, aguardar pelo menos 4 ms e validar VIN_ADC, INA219, OLED e seletor. Esperar PG baixo com a saída desligada. |
| ARMADO | HIGH somente após validações e comando manual | Qualificar VIN antes de habilitar. Observar saída e PG durante a janela de partida. |
| OPERAÇÃO | HIGH | Monitorar corrente, tensão, EFUSE_PG e tempo desde a última amostra válida. O LED verde indica condição normal. |
| FALHA | LOW imediato | Sobrecorrente, subtensão, perda de PG em operação ou medição inválida travam a saída. Acender o LED vermelho e registrar a causa. |
| REARME | LOW durante a verificação | Aceitar um novo acionamento manual com debounce, seguido de soltura, após a causa da falha ser removida. Retornar a SELF_TEST. |

Usar amostras novas e calibradas de VIN. Os limiares de 10,8 V para desarme e 11,4 V para rearmar vêm da proposta do Plano Técnico. Após a habilitação, medir o tempo até a confirmação da saída. Durante operação, registrar a queda de PG e desabilitar a carga. Nas verificações de corrente, usar o INA219 e tratar perda de comunicação ou estouro de escala como medida inválida. Para o ensaio de travamento, habilitar o IWDG do STM32 e renová-lo só após o ciclo válido de aquisição e controle. [Limites e comportamento da proteção](Limites_da_Protecao.md)

## Ordem funcional dos conectores

- OLED SSD1306: `GND, VCC, SCL, SDA`.
- UART J5: `TX, RX, GND`.
- SWD J6: `VTREF, SWDIO, SWCLK, NRST, GND`.
- INA219B em U3: o CAD usa o CI INA219BIDCNR e liga A0 e A1 a GND. A ordem dos conectores e a pinagem física da Black Pill serão conferidas nos exemplares. [Conferências físicas](Validacao_de_Bancada.md)

## Barramento compartilhado entre INA219 e OLED

| Sinal | Black Pill | INA219 | OLED DS1 | Pull-up da placa | Medição |
| --- | --- | --- | --- | --- | --- |
| `I2C_SCL` | PB6, pad 14 de U1 | U3.5 | DS1.3 | RPU1 | TP5 |
| `I2C_SDA` | PB7, pad 15 de U1 | U3.6 | DS1.4 | RPU2 | TP6 |

Use endereços de 7 bits. U3 responde em `0x40` com A0 e A1 no GND. O SSD1306 pode responder em `0x3C` ou `0x3D`, conforme a montagem do módulo. DS1.2 fornece 3,3 V. Os pull-ups do barramento devem ir à mesma alimentação. [INA219, tabela 1](https://www.ti.com/lit/ds/symlink/ina219.pdf) · [SSD1306, seção 8.1.5](https://www.digikey.com/htmldatasheets/production/2097726/0/0/1/ssd1306.pdf)

A frequência inicial é 100 kHz. Com o OLED conectado, use 300 ns como limite de subida e descida para SCL e SDA, seguindo a tabela 13-6 do SSD1306. Sem o OLED, a subida de SCL pode levar até 1 µs a 100 kHz segundo o INA219 e a especificação I²C. [SSD1306, tabela 13-6](https://www.digikey.com/htmldatasheets/production/2097726/0/0/1/ssd1306.pdf) · [INA219, seção 7.6](https://www.ti.com/lit/ds/symlink/ina219.pdf) · [NXP, UM10204](https://www.nxp.com/docs/en/user-guide/UM10204.pdf)

O roteamento da placa de uma camada usa JP38 em SCL e JP39 em SDA junto à Black Pill. Seus percursos medem cerca de 41 mm e 83 mm, respectivamente. Capture os dois sinais com os fios, o cabo e o OLED da montagem final. [Conferência de bancada](Validacao_de_Bancada.md#como-conferir-o-barramento-do-oled)

Estime o tempo de subida por `tᵣ ≈ 0,8473 × R_eq × C`. `R_eq` é a resistência efetiva dos pull-ups em paralelo na mesma linha. `C` inclui a placa, o módulo e o cabo. Os exemplos abaixo dão a capacitância total nominal que corresponde a 300 ns e ajudam a escolher os resistores que serão ensaiados. [Cálculo de pull-up da Texas Instruments](https://www.ti.com/lit/pdf/slva689)

| Pull-up em cada linha | Resistência efetiva | Capacitância para subida de 300 ns |
| --- | ---: | ---: |
| Um resistor de 4,7 kΩ | 4,70 kΩ | 75 pF |
| Dois resistores de 4,7 kΩ em paralelo | 2,35 kΩ | 151 pF |
| Um resistor de 2,2 kΩ | 2,20 kΩ | 161 pF |
| Um resistor de 1,5 kΩ | 1,50 kΩ | 236 pF |

Comece com os pull-ups do próprio OLED se estiverem ligados a 3,3 V. Se o módulo não tiver pull-ups, comece com RPU1/RPU2 de 4,7 kΩ. Se a subida ultrapassar 300 ns, reduza a resistência efetiva ou encurte o cabo. Aplique o cálculo a cada linha e confira o nível baixo, incluindo o pulso de reconhecimento (ACK) de cada dispositivo. Use 0,4 V como referência de nível baixo. A 3,3 V, um pull-up efetivo de 1,5 kΩ fornece cerca de 1,93 mA com a linha baixa a 0,4 V. [INA219, seção 7.5](https://www.ti.com/lit/ds/symlink/ina219.pdf) · [Ensaio com o módulo real](Validacao_de_Bancada.md#como-conferir-o-barramento-do-oled)

### Tempo disponível para monitorar a corrente

- Em um OLED de 128 × 64, os 1.024 bytes de uma tela completa ocupam pelo menos 92,16 ms a 100 kHz, contando nove pulsos por byte. Endereço, byte de controle, comandos e intervalos aumentam esse tempo. Um envio que ocupa o barramento durante toda a tela pode atrasar a leitura de corrente além da meta de 10 ms.
- Mantenha prioridade para as leituras do INA219 e atualize apenas a área alterada do OLED. Enquanto o motor estiver habilitado, divida a escrita em trechos curtos. Um trecho de 16 bytes, mais endereço e controle, leva cerca de 1,62 ms a 100 kHz antes dos comandos e intervalos. Permita que a aquisição use o barramento entre trechos e configure tempo limite para as transações.
- Com o INA219 em conversão contínua de tensão do shunt e do barramento, ambas a 12 bits e sem médias, um par de conversões leva 1,064 ms típico e até 1,172 ms nas condições da tabela do fabricante. O tempo de leitura no I²C e a decisão de desarme entram no orçamento. Confirme os 10 ms no ensaio com uma atualização do OLED em andamento. [INA219, seções 7.5 e 8.3](https://www.ti.com/lit/ds/symlink/ina219.pdf) · [Procedimento de desarme](Validacao_de_Bancada.md#como-conferir-os-limites-e-o-rearme)

## Avisos elétricos do esquemático

O Altium listou 13 redes sem pino classificado como fonte. Cada aviso foi conferido contra os pinos da rede compilada e o ponto que fornece tensão ou sinal no circuito. A regra permanece ativa para continuar detectando avisos em alterações futuras. [Como o Altium verifica estas redes](https://www.altium.com/documentation/altium-designer/schematic/design-validation)

| Redes | Origem do sinal ou da alimentação |
| --- | --- |
| `BTN_MENU`, `BTN_REARM`, `CURRENT_SEL` | RBTN1, RBTN2 e RSEL fixam o nível alto de 3,3 V. SW1, SW2 e SW3 levam as respectivas entradas ao GND quando fechados. |
| `EN_UVLO`, `OVLO_NODE` | R1, R2 e R3 formam o divisor de `VIN_FUSED` para os dois pinos de supervisão de U2. Q1 leva `EN_UVLO` ao nível baixo quando a carga deve permanecer desligada. |
| `PGTH_NODE` | R4 e R5 dividem a tensão em `VOUT_EFUSE` para o pino PGTH de U2. |
| `NRST`, `SWCLK`, `UART_RX` | São sinais de controle ou comunicação ligados pelos conectores J6 e J5. SWCLK vem do programador. UART_RX vem do transmissor externo. O programador também pode acionar NRST. |
| `VIN_F1`, `VIN_FUSED`, `VOUT` | A alimentação de J1 passa por F1, pelo MOSFET Q4, pelo eFuse U2 e pelo shunt RSH1. A verificação elétrica do Altium não acompanha a propagação de alimentação por esses dispositivos. |
| `VOUT_ADC` | RADC1/RADC2 dividem `VOUT`. RADC3 leva a tensão dividida ao ADC em PA0. CADC e D2/D3 filtram e protegem a entrada. |

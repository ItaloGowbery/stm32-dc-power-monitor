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

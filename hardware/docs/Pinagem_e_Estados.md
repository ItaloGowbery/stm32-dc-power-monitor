# Pinagem e estados do hardware

## Mapa lógico do STM32F411CEU6 / Black Pill

| Pino | Sinal | Direção/configuração | Polaridade e estado seguro | Observação |
|---|---|---|---|---|
| PA0 | VOUT_ADC | Entrada analógica, sem pull interno | Apenas monitoramento | Divisor 68 kΩ / 10 kΩ; clamps para 3,3 V e GND. |
| PA1 | BTN_MENU | Entrada digital | Ativo em nível baixo | Pull-up externo de 10 kΩ e capacitor de 100 nF; aplicar debounce. |
| PA2 | VIN_ADC | ADC1 canal 2, sem pull interno | Amostra válida após habilitar o canal e aguardar estabilização | U1 pad físico 28 na WeAct V3 de referência. |
| PA3 | VIN_SENSE_EN | Saída push-pull | Inicializar LOW; HIGH habilita a leitura sem ligar o motor | U1 pad físico 29, pull-down externo de 100 kΩ e SEL1 de U4. |
| PB0 | BTN_REARM | Entrada digital | Ativo em nível baixo | Pull-up externo de 10 kΩ e capacitor de 100 nF; rearme somente manual. |
| PB1 | CURRENT_SEL | Entrada digital | Ativo em nível baixo | Pull-up externo de 10 kΩ; seleciona 0,5 A ou 1,5 A no firmware. |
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
| RESET / SEM USB | LOW por hardware | Saída do motor desligada; Q1 mantém EN/UVLO baixo. |
| SELF_TEST | LOW | Com 3V3 estável, habilitar `VIN_SENSE_EN`, aguardar pelo menos 4 ms e validar VIN_ADC, INA219, OLED e seletor. Esperar PG baixo com a saída desligada. |
| ARMADO | HIGH somente após validações | Exigir comando manual quando houver falha travada. Qualificar VIN antes de habilitar. Em seguida, observar saída e PG durante a janela de partida. |
| OPERAÇÃO | HIGH | Monitorar corrente, tensão, EFUSE_PG e temporizações; LED verde indica condição normal. |
| SOBRECORRENTE / PERDA DE PG | LOW imediato | Travar a falha, acender LED vermelho, registrar causa e impedir religamento automático. |
| REARME | LOW durante a verificação | Aceitar somente botão manual com debounce, botão solto após o comando e causa da falha removida; então retornar a SELF_TEST. |

Os limiares de 10,8 V para desarme e 11,4 V para rearmar vêm da proposta do Plano Técnico. Usar a tensão calibrada de VIN, com amostra válida e estabilidade temporal. Qualificar alimentação e sensores com `LOAD_EN` baixo. Acionar a carga somente após o comando de rearme e esperar a rampa de saída para verificar PG e INA219. O PG tem limiar nominal de subida em 9,68 V na saída e precisa ser conferido sob carga e durante a partida do motor.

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

# eFuse STM32 — Mapa de pinos e estados seguros Rev. 0.4

Atualização: 2026-12-03, conferência com a Rev05H
Estado: base de firmware e integração; confirmar a pinagem física dos módulos antes de congelar os footprints.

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
| PB6 | I2C1_SCL | AF4, open-drain | Barramento em repouso HIGH | Popular apenas um conjunto de pull-ups no sistema. |
| PB7 | I2C1_SDA | AF4, open-drain | Barramento em repouso HIGH | Compartilhado por INA219 e OLED SSD1306. |
| PA9 | USART1_TX | AF7, saída | HIGH em repouso | Conector de diagnóstico J5. |
| PA10 | USART1_RX | AF7, entrada | HIGH em repouso | Conector de diagnóstico J5. |
| PB8 | LED_OK | Saída push-pull | Ativo em nível alto; iniciar LOW | LED verde com resistor de 680 Ω. |
| PB9 | LED_FAULT | Saída push-pull | Ativo em nível alto; iniciar conforme política de autoteste | LED vermelho com resistor de 680 Ω. |
| PB10 | BUZZER_EN | Saída push-pull opcional | Ativo em nível alto; iniciar LOW | Não popular o buzzer se a função não for exigida. |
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

Os limiares de 10,8 V para desarme e 11,4 V para rearmar vêm da proposta do Plano Técnico. Usar a tensão calibrada de VIN, com amostra válida e estabilidade temporal. Qualificar alimentação e sensores com `LOAD_EN` baixo. Acionar a carga somente após o comando de rearme e esperar a rampa de saída para verificar PG e INA219. Na Rev04P, o PG tem limiar nominal de subida em 9,68 V na saída e precisa ser conferido sob carga e durante a partida do motor.

## Ordem funcional dos conectores

- OLED SSD1306: `GND, VCC, SCL, SDA`.
- UART J5: `TX, RX, GND`.
- SWD J6: `VTREF, SWDIO, SWCLK, NRST, GND`.
- INA219B em U3: o CAD usa o CI INA219BIDCNR e liga A0 e A1 a GND. Se a equipe usar um módulo pronto como variante, conferir a ordem dos seus pinos, o endereço e o shunt. [Matriz de footprints](Matriz_de_Footprints_Rev04.md)

## Regra para congelamento mecânico

O nome do módulo não determina o footprint. Antes do roteamento final, medir com paquímetro o comprimento, a largura, a altura, o passo entre fileiras, o diâmetro e a posição dos furos e a ordem real dos pinos da Black Pill, do INA219 e do OLED. Fotografias são úteis para auditoria e documentação, mas não são obrigatórias se essas medidas e marcações forem fornecidas com clareza.

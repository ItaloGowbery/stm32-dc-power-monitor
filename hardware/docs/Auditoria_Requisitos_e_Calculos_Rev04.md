# eFuse STM32 - Auditoria de requisitos e cálculos Rev. 0.4

Data: 2026-11-28
Estado: revisão elétrica documental; ainda não é liberação para fabricação.

## Fontes e precedência adotada

1. As decisões do usuário e a autorização do professor prevalecem sobre as alternativas ainda abertas nos documentos preliminares.
2. O `Documento Mestre Rev. 0.1` define o objetivo acadêmico, os requisitos funcionais e os critérios candidatos de validação.
3. O `Plano Técnico Rev. 0.2` é um guia de execução e contém propostas, não ordens imutáveis de projeto.
4. A alternativa integrada TPS259474L foi autorizada pelo professor e substitui o conjunto discreto PMOS + INA180 + comparador + latch, mantendo proteção rápida independente do firmware.
5. As fotografias sugeridas no plano serviam para identificação e revisão cruzada. Elas não são obrigatórias se dimensões, marcações e ordem dos pinos forem registradas de forma inequívoca.

## Matriz de conformidade

| Requisito consolidado | Implementação Rev. 0.4 | Situação e evidência faltante |
|---|---|---|
| STM32F411CEU6 / Black Pill | U1, módulo alimentado por USB | Arquitetura definida; footprint e capacidade do regulador dependem do exemplar físico. |
| Entrada 12 V, faixa de trabalho 10,8 a 13,2 V | J1, F1, SMBJ14A e TPS259474L | Circuito definido; ensaio de limiares e transientes pendente. |
| Limites de software 0,5 A e 1,5 A | CURRENT_SEL em PB1 e medição INA219 | Hardware de seleção definido; firmware e calibração ainda precisam ser demonstrados. |
| Proteção rápida independente | Circuit breaker e latch-off do TPS259474L | Função independente do MCU; tempo de corte e energia ainda não foram medidos. |
| Rearme manual e saída segura | LOAD_EN fail-safe, botão BTN_REARM e variante latch-off | Topologia coerente; ensaios de reset, perda de USB e falha persistente pendentes. |
| Medição de corrente e tensão | INA219B + shunt 50 mΩ; ADC VOUT | Circuito definido; precisão, offset e calibração pendentes. |
| OLED, LEDs e botão de navegação | SSD1306 I2C, LED_OK, LED_FAULT e BTN_MENU | Interfaces definidas; módulo e mecânica pendentes. |
| I2C e UART reais | PB6/PB7 e PA9/PA10 | Conectores e sinais definidos; comunicação ainda não demonstrada. |
| PCB de duas camadas | PCB roteada de 100 × 80 mm, com planos GND superior e inferior | A Rev05H tem DRC sem violações nas regras executadas, ERC revisado e Gerbers conferidos. Revisão física e liberação do processo de fabricação pendentes. [Estado atual](Estado_Atual.md) |
| Buzzer | Circuito Q3/BZ1 marcado DNP | Mantido como opção documental; não consta na lista mínima atual fornecida pelo usuário. |

## Auditoria do TPS259474L

O símbolo usa a pinagem funcional correta do encapsulamento RPW de 10 pinos: EN/UVLO 1, OVLO 2, PG 3, PGTH 4, IN 5, OUT 6, DVDT 7, GND 8, ILM 9 e ITIMER 10. O componente escolhido é a variante de circuit breaker com latch-off.

### Limiar de entrada

Valores: R1 = 470 kΩ, R2 = 10,7 kΩ e R3 = 48,1 kΩ, todos 1%.

| Função | Resultado nominal | Faixa calculada com resistores 1% e limiar interno do datasheet |
|---|---:|---:|
| UVLO, subida | 10,79 V | 10,45 a 11,20 V |
| UVLO, descida típica | 9,80 V | Caracterizar em bancada |
| OVLO, subida | 13,19 V | 12,77 a 13,69 V |
| OVLO, descida típica | 11,98 V | Caracterizar em bancada |

O UVLO de hardware é uma barreira de retaguarda. Em uma rampa descendente, o firmware deve comandar o desarme em 10,8 V. O rearme depende de VIN válido, autoteste e comando manual. Após a habilitação, PG confirma o estado da saída.

**Canal de entrada na Rev04N.** O Documento Mestre pede verificar tensão e sensor com a saída desligada antes da tentativa controlada. O Plano Técnico propõe desarme abaixo de 10,8 V e rearme a partir de 11,4 V. O novo canal lê `VIN_FUSED` sem habilitar a carga. `EFUSE_PG` continua sendo informação de saída.

`RVIN1 = 49,9 kΩ`, `RVIN2 = 4,99 kΩ` e `RVIN3 = 10,0 kΩ`, todos 0,1%. U4 é o `TMUX1511PWR`, alimentado em 3,3 V com desacoplamento de 100 nF. PA3 controla SEL1 e tem pull-down externo de 100 kΩ. PA2 recebe `VIN_ADC`, com 100 nF para GND e a descarga de RVIN3. Os canais não usados de U4 ficam aterrados com SEL baixo.

| VIN_FUSED | VIN_ADC nominal com U4 ligado | Código ideal para 12 bits e VDDA = 3,300 V |
|---:|---:|---:|
| 10,8 V | 0,675 V | 838 |
| 11,4 V | 0,713 V | 885 |
| 12,0 V | 0,750 V | 931 |
| 13,2 V | 0,826 V | 1.024 |

A razão nominal, desprezando a resistência de U4, é `(RVIN2 ∥ RVIN3) / (RVIN1 + RVIN2 ∥ RVIN3) = 0,062539`. A resistência de Thévenin vale aproximadamente 3,12 kΩ e a constante de tempo nominal é 0,312 ms. Aguardar pelo menos 4 ms após habilitar o canal e calibrar com a referência real do ADC. Os códigos da tabela servem para conferência em bancada.

Com U4 aberto, o divisor anterior à chave tem razão 1/11. Com 28 V aplicados apenas como hipótese para verificar margem do divisor, `VIN_DIV` seria aproximadamente 2,55 V, abaixo dos 3,6 V especificados pela TI para a proteção desenergizada. Essa hipótese não amplia a faixa permitida do eFuse nem dos outros componentes de entrada. Validar alimentação em ambas as ordens, rampas, tensões residuais, comportamento do ADC e margens de transientes no protótipo.

Referências para este bloco. [Chave analógica e desenho PW0014A, Texas Instruments](https://www.ti.com/lit/ds/symlink/tmux1511.pdf) · [ADC do STM32F411, STMicroelectronics](https://www.st.com/resource/en/datasheet/stm32f411ce.pdf) · [Pinagem do módulo de referência, WeAct Studio](https://github.com/WeActStudio/WeActStudio.MiniSTM32F4x1).

### Power Good

Na Rev04P, R4 = 47,0 kΩ e R5 = 6,65 kΩ, ambos 1%. A asserção ocorre nominalmente com VOUT_EFUSE em 9,68 V e a desasserção em 8,79 V. Os extremos calculados são **9,37 a 10,06 V** na subida e **8,53 a 9,18 V** na descida. Foram combinados os extremos de resistência, limiar e corrente de fuga do PGTH pela relação `VOUT_EFUSE = VPGTH × (1 + R4/R5) + IPGTH × R4`. A faixa na subida oferece margem nominal em relação aos 11,4 V de entrada, considerando que a tensão na saída também depende da fonte, da carga, da rampa e da queda no caminho de potência. [Datasheet do TPS25947, seções 6.5 e 7.3](https://www.ti.com/lit/ds/symlink/tps25947.pdf)

Qualificar o rearme em `VIN_ADC` antes de habilitar a carga. Depois de habilitar, aguardar a rampa e verificar `EFUSE_PG` e a saída medida pelo INA219. Caracterizar em bancada o comportamento de PG e a margem sob partida.

### Sobrecorrente e temporização

- RILM = 1,65 kΩ resulta em 2,028 A típico.
- O datasheet especifica aproximadamente 1,8 a 2,2 A para esse valor. Portanto, o limite não é um ponto exato de 2,000 A.
- CITIMER = 2,2 nF fornece cerca de 1,85 ms de blanking típico.
- CDV = 3,3 nF fornece rampa de saída próxima de 20 ms a 12 V.
- A corrente de partida do motor ainda pode ultrapassar o limiar ou consumir o blanking. Não elevar o limite sem medir pico e duração.

## Shunt e INA219

Com RSH1 = 50 mΩ:

| Corrente | Queda no shunt | Dissipação |
|---:|---:|---:|
| 0,5 A | 25 mV | 12,5 mW |
| 1,5 A | 75 mV | 112,5 mW |
| 2,028 A | 101,4 mV | 205,6 mW |

O WSL2512 de 1 W tem margem térmica em regime, mas ainda é necessário validar pulso, temperatura do cobre, erro de tolerância e conexão Kelvin. A calibração INA219 com Current_LSB de 100 µA/bit e shunt de 50 mΩ resulta em CAL = 8192.

## ADC de VOUT

O divisor Rev. 0.4 usa 68 kΩ / 10 kΩ, seguido de 1 kΩ e 100 nF:

- VADC a 12 V: 1,538 V.
- VADC a 13,2 V: 1,692 V.
- VADC a 23 V: 2,949 V.
- VADC a 28 V sem clamp: 3,590 V. Essa condição está fora da faixa de operação recomendada do TPS25947 e depende dos clamps.
- Resistência de Thévenin do divisor: 8,718 kΩ.
- Resistência efetiva com RADC3: 9,718 kΩ.
- Constante de tempo aproximada com CADC = 100 nF: 0,972 ms.

Os clamps foram fixados como BAT54WS-7-F em SOD-323. Deve-se testar backfeed no rail de 3,3 V quando a lógica estiver desligada e VOUT estiver presente. A estratégia segura continua sendo manter a entrada dentro da faixa e desligar o eFuse por OVLO; os diodos não substituem essa proteção.

## Diodo do motor

D4 foi fixado como SS34-E3/57T, 3 A, 40 V, encapsulamento SMC/DO-214AB. A seleção é adequada como candidato inicial para motor DC escovado unidirecional. Ela não pode ser generalizada para motor brushless com eletrônica interna, carga regenerativa ou motor cuja energia indutiva exceda a capacidade do diodo e do layout.

## Inconsistências corrigidas nesta auditoria

- A capacitância local de saída do esquemático é 47 µF, não 470 µF. O cálculo de inrush capacitivo da planilha foi alinhado para 47 µF; capacitância externa deve ser somada separadamente.
- BAT54 foi substituído por BAT54WS-7-F com encapsulamento definido.
- SS34 foi fixado como SS34-E3/57T e o encapsulamento corrigido de SMB para SMC/DO-214AB.
- A arquitetura integrada não necessita do latch discreto LATCH_REARM/HW_ARMED do plano antigo; o latch-off interno é reiniciado por sequência deliberada de LOAD_EN.

## Bloqueios de liberação

1. Medidas e pinagem física da Black Pill, OLED e eventual módulo INA219.
2. Corrente em vazio, sob carga, de partida e de rotor bloqueado do motor.
3. Escolha dos bornes, fusível, botões, LEDs e conectores reais.
4. Substituição dos símbolos-caixa gerados por símbolos de biblioteca com tipos elétricos corretos e footprints atribuídos. Na versão atual, os pinos foram criados como passivos; portanto, um ERC sem mensagens não provaria integridade elétrica.
5. Posicionamento, roteamento, DRC, Gerbers e inspeção 3D.
6. Ensaios progressivos e registro das formas de onda.

Uma análise estática do gerador encontrou 66 referências únicas, sem designadores duplicados. Todas as redes têm pelo menos dois terminais, exceto `SPARE_PB12`, que é uma reserva intencional. Essa verificação confirma a coerência básica dos nomes de rede, mas não substitui ERC com símbolos reais nem DRC da PCB.

## Fontes primárias

- Texas Instruments, TPS25947 Rev. C: https://www.ti.com/lit/ds/symlink/tps25947.pdf
- Texas Instruments, INA219: https://www.ti.com/lit/ds/symlink/ina219.pdf
- Diodes Incorporated, BAT54WS Rev. 14: https://www.diodes.com/datasheet/download/BAT54WS.pdf
- Vishay, SS32-SS36, documento 88751: https://www.vishay.com/docs/88751/ss32.pdf

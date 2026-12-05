# Lista de materiais do eFuse STM32 de uma camada

A revisão de uma camada parte dos 77 itens da Rev05N e usa 39 jumpers, totalizando 116 referências. A contagem inclui 10 pontos de teste previstos na PCB. BZ1, Q3 e RBZ são opcionais e ficam sem montagem na primeira versão. A montagem de RPU1 e RPU2 depende do OLED utilizado. As referências de componentes e as medidas dos encapsulamentos devem ser confirmadas antes do pedido definitivo. [Estado da placa e critérios do circuito](PCB_Uma_Camada.md)

Os footprints abaixo são os da PCB de uma camada. As peças de superfície são montadas na face inferior. As peças com terminais passantes ficam na face superior e são soldadas por baixo. Os resistores de sinal usam 0603. R1 a R3 exigem ±0,1%, 0,1 W e até ±25 ppm/°C. O código de C3 é TDK C2012X7R1H475K125AE. [Conferência dos exemplares](Validacao_de_Bancada.md)

## Circuitos integrados e módulos

| Referências | Qtd. no CAD | Valor ou função | Footprint de referência | Seleção ou condição de montagem |
| --- | ---: | --- | --- | --- |
| U1 | 1 | Módulo Black Pill com STM32F411CEU6 | `WEACT_BLACKPILL_V3_DIP40_SWD_REF` | Conferir pinagem, dimensões, o par de barras e o acesso ao USB no exemplar |
| U2 | 1 | TI TPS259474LRPWR, fusível eletrônico da carga | `RPW0010A-MFG` | Confirmar capacidade de montagem do encapsulamento QFN |
| U3 | 1 | TI INA219BIDCNR, sensor I²C de corrente e tensão | `DCN_8_TI` | Circuito integrado na placa com RSH1 externo |
| U4 | 1 | TI TMUX1511PWR, chave analógica da leitura da tensão de entrada | `TI_PW0014A_TSSOP14` | Candidato |
| U5 | 1 | TI LM74700QDBVRQ1, controle da proteção contra inversão | `TI_DBV0006A_LM74700` | SOT-23-6 |
| DS1 | 1 | Módulo OLED SSD1306 I²C | `HDR_1X4_P2.54_PROVISIONAL` | Conferir tensão, ordem de GND, VCC, SCL e SDA e passo de 2,54 mm no exemplar |

## Fusível, diodos e transistores

| Referências | Qtd. no CAD | Valor ou função | Footprint de referência | Seleção ou condição de montagem |
| --- | ---: | --- | --- | --- |
| F1 | 1 | Fusível de entrada, 2 A lento com especificação DC | `FUSE_UMZ250_11.1X4.2` | Schurter UMZ 250 3404.2419.11, conjunto com clipes. Ilhas de 3 × 4,75 mm a 8,5 mm entre centros. Reservar acesso para troca na face inferior. [Schurter](https://www.schurter.com/en/datasheet/UMZ_250) |
| D1 | 1 | TVS bidirecional SMBJ14CA | `SMB_DO214AA` | Littelfuse SMBJ14CA |
| D2, D3 | 2 | Diodo Schottky para proteção de medição | `SOD323` | Diodes BAT54WS-7-F |
| D4 | 1 | Diodo de retorno do motor | `SMC_DO214AB` | Vishay SS34-E3/57T em SMC. Confirmar encapsulamento se houver substituição. [Vishay](https://www.vishay.com/docs/88751/ss32.pdf) |
| Q1 | 1 | Transistor de bloqueio da carga | `SOT23_3` | Diodes MMBT3904-7-F candidato |
| Q2 | 1 | MOSFET de comando do rearme | `SOT23_3` | Diodes 2N7002K-7 candidato |
| Q3 | 1 | Transistor para o buzzer | `SOT23_3` | MMBT3904-7-F. Opcional junto com BZ1 e RBZ |
| Q4 | 1 | Diodes DMT6007LFG-7, MOSFET de bloqueio da inversão | `DIODES_POWERDI3333_8_DMT6007` | PowerDI3333-8 com pad exposto |

## Interface, conectores e sinalização

| Referências | Qtd. no CAD | Valor ou função | Footprint de referência | Seleção ou condição de montagem |
| --- | ---: | --- | --- | --- |
| J1 | 1 | Borne de entrada de 12 V, 2 polos, passo 5,08 mm | `TB_2P_P5.08_PROVISIONAL` | Phoenix Contact 1715721, passo de 5,08 mm e furos de 1,3 mm conferidos no CAD. Conferir a saída do cabo e o acesso a F1. [Phoenix Contact](https://www.phoenixcontact.com/en-fr/products/pcb-terminal-block-mkds-15-2-508-1715721) |
| J2 | 1 | Borne de saída do motor, 2 polos, passo 5,08 mm | `TB_2P_P5.08_PROVISIONAL` | Phoenix Contact 1715721, mesmo padrão de J1. Conferir o espaço de montagem e a saída do cabo |
| J5 | 1 | UART 3V3 | `HDR_1X3_P2.54` | Candidato |
| J6 | 1 | SWD | `HDR_1X5_P2.54` | Candidato |
| LED1 | 1 | LED verde, pino 1 cátodo e pino 2 ânodo | `LED_KINGBRIGHT_1608_K1_A2` | Kingbright APT1608LZGCK. A marca de polaridade indica o lado do pad 1, ligado ao GND. Conferir o brilho com 680 Ω. [Kingbright](https://www.kingbrightusa.com/images/catalog/spec/apt1608lzgck.pdf#page=1) |
| LED2 | 1 | LED vermelho, pino 1 cátodo e pino 2 ânodo | `LED_KINGBRIGHT_1608_K1_A2` | Kingbright APT1608SURCK. A marca de polaridade indica o lado do pad 1, ligado ao GND. [Kingbright](https://www.kingbrightusa.com/images/catalog/spec/apt1608surck.pdf#page=1) |
| SW1 | 1 | Botão momentâneo do menu do display | `SW_SKHHAJA010_P6.5X4.5` | Alps Alpine SKHHAJA010. Quatro furos de 1,0 mm em um retângulo de 6,5 × 4,5 mm. [Alps Alpine](https://tech.alpsalpine.com/e/products/detail/SKHHAJA010/) |
| SW2 | 1 | Botão momentâneo de rearme da proteção | `SW_SKHHAJA010_P6.5X4.5` | Alps Alpine SKHHAJA010, mesmo padrão de SW1 |
| SW3 | 1 | Seletor de 0,5 A / 1,5 A | `HDR_1X2_P2.54_PROVISIONAL` | Barra de 2 pinos com um jumper removível. Confirmar a posição correspondente no firmware |
| BZ1 | 1 | ACTIVE BUZZER 3V3 DNP | `BUZZER_D12_P7.6_PROVISIONAL` | Opcional · DNP |

## Capacitores

| Referências | Qtd. no CAD | Valor ou função | Footprint de referência | Seleção ou condição de montagem |
| --- | ---: | --- | --- | --- |
| C1 | 1 | 1 uF X7R 25 V | `C_0805_2012` | Candidato |
| C2 | 1 | 47 µF, mínimo de 25 V, baixa resistência interna (ESR) | `CAP_RADIAL_D6.3_P2.5_PROVISIONAL` | Panasonic EEUFR1J470, 47 µF / 63 V. Corpo de 6,3 mm de diâmetro e 11,2 mm de altura. Passo de 2,5 mm. [Panasonic](https://industrial.panasonic.com/ww/products/pt/aluminum-cap-lead/models/EEUFR1J470) |
| C3 | 1 | 4.7 uF X7R 50 V | `C_0805_2012` | Candidato |
| C4 | 1 | 100 nF 25 V | `C_0603_1608` | Candidato |
| C5 | 1 | 47 µF, mínimo de 25 V | `CAP_RADIAL_D6.3_P2.5_PROVISIONAL` | Panasonic EEUFR1J470, mesmo modelo de C2. O terminal positivo fica no pad 1 |
| C6, CADC, CVIN1, CVIN2 | 4 | 100 nF X7R | `C_0603_1608` | Candidato |
| C7 | 1 | 10 uF 6.3 V | `C_0805_2012` | Candidato |
| C8 | 1 | 100 nF, X7R, 50 V | `C_0805_2012` | Capacitância efetiva mínima de 22 nF em operação |
| C9 | 1 | 220 nF, X7R, 50 V | `C_0805_2012` | Capacitância efetiva mínima de 100 nF em operação |
| CBTN1, CBTN2 | 2 | 100 nF | `C_0603_1608` | Candidato |
| CDV | 1 | 3,3 nF, C0G, ±5%, 50 V | `C_0603_1608` | Murata GRM1885C1H332JA01, com sufixo de embalagem conforme a compra. [Murata](https://www.murata.com/-/media/webrenewal/tool/library/common-pdf/static-model/component-list-s-mlcc-2608.ashx?la=en-us#page=187) |
| CIT | 1 | 2,2 nF, C0G, ±5%, 50 V | `C_0603_1608` | Murata GRM1885C1H222JA01, com sufixo de embalagem conforme a compra. [Murata](https://www.murata.com/-/media/webrenewal/tool/library/common-pdf/static-model/component-list-s-mlcc-2608.ashx?la=en-us#page=187) |

## Resistores

| Referências | Qtd. no CAD | Valor ou função | Footprint de referência | Seleção ou condição de montagem |
| --- | ---: | --- | --- | --- |
| R1 | 1 | 453 kΩ ±0,1% | `R_0603_1608` | Yageo RT0603BRD07453KL |
| R2 | 1 | 16,2 kΩ ±0,1% | `R_0603_1608` | Yageo RT0603BRD0716K2L |
| R3 | 1 | 44,2 kΩ ±0,1% | `R_0603_1608` | Yageo RT0603BRD0744K2L |
| R4 | 1 | 47 k 1% | `R_0603_1608` | Candidato |
| R5 | 1 | 6.65 k 1% | `R_0603_1608` | Candidato |
| RADC1 | 1 | 68 k 1% | `R_0603_1608` | Candidato |
| RADC2, RBTN1, RBTN2, RPG, RSEL | 5 | 10 k 1% | `R_0603_1608` | Candidato |
| RADC3 | 1 | 1 k 1% | `R_0603_1608` | Candidato |
| RB1, RG1, RVIN4 | 3 | 100 k 1% | `R_0603_1608` | Candidato |
| RBE1 | 1 | 1 M 1% | `R_0603_1608` | Candidato |
| RBZ | 1 | 4.7 k 1% DNP | `R_0603_1608` | Opcional · DNP |
| RILM | 1 | 1.65 k 1% | `R_0603_1608` | Candidato |
| RLED1, RLED2 | 2 | 680 R 1% | `R_0603_1608` | Candidato |
| RPU1, RPU2 | 2 | 4,7 kΩ ±1%, resistores do barramento I²C | `R_0603_1608` | Montar conforme a resistência total do barramento com o OLED conectado |
| RSH1 | 1 | Resistor de medição de 50 mΩ, ±1%, 1 W | `R_2512_6432` | Vishay WSL2512R0500FEA candidato. Preservar as conexões de medição separadas |
| RVIN1 | 1 | 49.9 k 0.1% | `R_0603_1608` | Candidato |
| RVIN2 | 1 | 4.99 k 0.1% | `R_0603_1608` | Candidato |
| RVIN3 | 1 | 10.0 k 0.1% | `R_0603_1608` | Candidato |

## Pontos de teste

| Referências | Qtd. no CAD | Valor ou função | Footprint de referência | Seleção ou condição de montagem |
| --- | ---: | --- | --- | --- |
| TP1 | 1 | VIN_FUSED | `TESTPOINT_P1.6` | Candidato |
| TP2 | 1 | VOUT | `TESTPOINT_P1.6` | Candidato |
| TP3 | 1 | 3V3 | `TESTPOINT_P1.6` | Candidato |
| TP4 | 1 | GND | `TESTPOINT_P1.6` | Candidato |
| TP5 | 1 | I2C_SCL | `TESTPOINT_P1.6` | Candidato |
| TP6 | 1 | I2C_SDA | `TESTPOINT_P1.6` | Candidato |
| TP7 | 1 | LOAD_EN | `TESTPOINT_P1.6` | Candidato |
| TP8 | 1 | EFUSE_PG | `TESTPOINT_P1.6` | Candidato |
| TP9 | 1 | Lado de entrada do shunt, rede VOUT_EFUSE | `TESTPOINT_P1.6` | Candidato |
| TP10 | 1 | Lado de saída do shunt, rede VOUT | `TESTPOINT_P1.6` | Candidato |

## Jumpers de fio

| Referência | Rede | Distância entre centros dos furos |
| --- | --- | ---: |
| JP2 | PGTH_NODE | 7,2 mm |
| JP3 | 3V3 | 7,7 mm |
| JP4 | 3V3 | 5,1 mm |
| JP5 | 3V3 | 12,2 mm |
| JP6 | 3V3 | 6,0 mm |
| JP7 | I2C_SCL | 11,8 mm |
| JP8 | VOUT_EFUSE, derivação de teste para TP9 | 38,3 mm |
| JP9 | 3V3 | 7,0 mm |
| JP10 | GND | 5,1 mm |
| JP11 | GND | 3,8 mm |
| JP12 | GND | 4,5 mm |
| JP13 | GND | 4,2 mm |
| JP14 | GND | 18,8 mm |
| JP15 | EN_UVLO | 11,6 mm |
| JP16 | I2C_SDA | 20,1 mm |
| JP17 | I2C_SCL | 10,2 mm |
| JP18 | I2C_SCL | 34,6 mm |
| JP19 | I2C_SDA | 5,6 mm |
| JP20 | I2C_SDA | 26,0 mm |
| JP21 | GND | 4,3 mm |
| JP22 | GND | 4,1 mm |
| JP23 | EFUSE_PG | 39,3 mm |
| JP24 | VOUT, entre TP2 e TP10 | 46,1 mm |
| JP25 | VOUT, até o divisor de RADC1 | 6,8 mm |
| JP26 | VOUT, até os pontos de teste | 38,9 mm |
| JP27 | VIN_FUSED, até o divisor RVIN1/RVIN2 | 56,4 mm |
| JP28 | GND do seletor SW3 | 7,4 mm |
| JP29 | BTN_MENU | 16,0 mm |
| JP30 | BTN_REARM | 28,7 mm |
| JP31 | CURRENT_SEL | 31,5 mm |
| JP32 | EFUSE_PG | 34,0 mm |
| JP33 | CURRENT_SEL | 19,3 mm |
| JP34 | NRST | 4,4 mm |
| JP35 | VIN_SENSE_EN | 15,3 mm |
| JP36 | VOUT_ADC | 5,3 mm |
| JP37 | UART_TX | 31,7 mm |
| JP38 | I2C_SCL | 27,4 mm |
| JP39 | I2C_SDA | 19,0 mm |
| JP40 | BTN_MENU | 7,9 mm |

Preveja 39 trechos de fio isolado na face superior, com terminais que entrem nos furos de 0,8 mm. Some ao percurso o comprimento dos terminais de solda. Solde pela face inferior. Passe JP22 sobre JP18, JP23 sobre JP8, JP29 sobre JP14, JP30 sobre JP6 e JP37 sobre JP31. Os novos fios JP38 e JP39 contornam as barras de pinos da Black Pill e passam sobre outros fios isolados. Monte-os após os fios que eles cruzam. Os desenhos dos furos estão na biblioteca de jumpers do projeto. [Biblioteca de jumpers](../libraries/eFuse_STM32_Jumpers.PcbLib)

Siga os guias da camada **Mechanical 16**. O percurso mede cerca de 7,7 mm para JP2, 27,8 mm para JP20, 45,5 mm para JP23, 58,5 mm para JP26, 72,8 mm para JP27, 32,8 mm para JP30 e 38,0 mm para JP31. Os guias indicam as dobras necessárias para contornar peças e fios. Some o comprimento dos terminais a essas medidas. Confira a passagem dos fios com as peças físicas.

Os guias medem 55,7 mm para JP32, 19,4 mm para JP33, 4,8 mm para JP34, 69,9 mm para JP35, 5,8 mm para JP36, 40,9 mm para JP37, 41,4 mm para JP38, 83,0 mm para JP39 e 8,0 mm para JP40. JP38 cruza JP12. JP39 cruza JP5, JP29, JP30, JP31, JP35 e JP37. Confira a altura disponível sob a Black Pill encaixada nos soquetes.

| Ponto de JP20 | X no Altium | Y no Altium |
| --- | ---: | ---: |
| Furo 1 | 75,49 mm | 40,34 mm |
| Dobra 1 | 75,49 mm | 47,32 mm |
| Dobra 2 | 70,99 mm | 51,82 mm |
| Dobra 3 | 70,99 mm | 64,26 mm |
| Furo 2 | 69,60 mm | 65,66 mm |

## Itens externos e de montagem

- Uma fonte de 12 Vcc, um motor de 12 Vcc e um cabo USB adequado à Black Pill. Registrar corrente nominal da fonte e as correntes de partida e de operação do motor.
- Cabos de alimentação e do motor, conectores de encaixe do OLED e da Black Pill conforme os exemplares, e espaçadores se necessários para acesso à face inferior.
- Pontos de teste podem ser simples áreas de cobre. A lista de compra só precisa incluir terminais de teste se forem escolhidos para a montagem.

# BOM de engenharia do eFuse STM32 Rev05J

A lista contém os 73 designadores da Rev05J. Em relação à Rev05H, R1, R2 e R3 têm novos valores e códigos de compra. Os footprints foram preservados. As quantidades incluem itens opcionais e pontos de teste. [Conferência da Rev05J](../validation/Conferencia_Arquivo_Rev05J.txt)

Para o pedido definitivo, confirmar a variante dos conectores, fusível, módulo Black Pill, OLED e pulsadores pelos exemplares. Confirmar também a presença de pull-ups no OLED antes de decidir se RPU1 e RPU2 serão montados. [Ficha de medições](Ficha_de_Medicoes_Pendentes_Rev04.md)

| Referências | Qtd. no CAD | Valor ou função no esquemático | Footprint | Situação |
| --- | ---: | --- | --- | --- |
| BZ1 | 1 | ACTIVE BUZZER 3V3 DNP | `BUZZER_D12_P7.6_PROVISIONAL` | Opcional · DNP |
| C1 | 1 | 1 uF X7R 25 V | `C_0805_2012` | Candidato |
| C2 | 1 | 47 uF 25 V LOW ESR | `CAP_RADIAL_D6.3_P2.5_PROVISIONAL` | Panasonic EEUFR1J470, 47 µF / 63 V |
| C3 | 1 | 4.7 uF X7R 50 V | `C_0805_2012` | Candidato |
| C4 | 1 | 100 nF 25 V | `C_0603_1608` | Candidato |
| C5 | 1 | 47 uF 25 V | `CAP_RADIAL_D6.3_P2.5_PROVISIONAL` | Panasonic EEUFR1J470, 47 µF / 63 V |
| C6, CADC, CVIN1, CVIN2 | 4 | 100 nF X7R | `C_0603_1608` | Candidato |
| C7 | 1 | 10 uF 6.3 V | `C_0805_2012` | Candidato |
| CBTN1, CBTN2 | 2 | 100 nF | `C_0603_1608` | Candidato |
| CDV | 1 | 3.3 nF C0G | `C_0603_1608` | Candidato |
| CIT | 1 | 2.2 nF C0G | `C_0603_1608` | Candidato |
| D1 | 1 | SMBJ14A TVS (K-A) | `SMB_DO214AA` | Littelfuse SMBJ14A, coordenação do circuito pendente |
| D2, D3 | 2 | BAT54 CLAMP A-K | `SOD323` | Candidato |
| D4 | 1 | SS34 FLYBACK A-K | `SMC_DO214AB` | Candidato |
| DS1 | 1 | OLED SSD1306 I2C MODULE | `HDR_1X4_P2.54_PROVISIONAL` | Conferir exemplar |
| F1 | 1 | 2 A SLOW - DC RATED | `FUSE_5X20_P22.5_PROVISIONAL` | Cartucho Littelfuse 0477002.MXP candidato. Porta-fusível depende de revisão mecânica |
| J1 | 1 | DC INPUT 12 V | `TB_2P_P5.08_PROVISIONAL` | Phoenix Contact 1715721 candidato. Interferência com porta-fusível OGN na posição atual |
| J2 | 1 | PROTECTED OUTPUT | `TB_2P_P5.08_PROVISIONAL` | Phoenix Contact 1715721 candidato. Conferir orientação e acesso dos cabos |
| J5 | 1 | UART 3V3 | `HDR_1X3_P2.54` | Candidato |
| J6 | 1 | SWD | `HDR_1X5_P2.54` | Candidato |
| LED1 | 1 | GREEN LED A-K | `LED_0603_A1_K2_PROVISIONAL` | Kingbright APT1608LZGCK. Conferir brilho com 680 Ω e orientar pelo cátodo |
| LED2 | 1 | RED LED A-K | `LED_0603_A1_K2_PROVISIONAL` | Kingbright APT1608SURCK. Orientar pelo cátodo |
| Q1 | 1 | MMBT3904 INHIBIT | `SOT23_3` | Candidato |
| Q2 | 1 | 2N7002 RELEASE | `SOT23_3` | Candidato |
| Q3 | 1 | MMBT3904 BUZZER DNP | `SOT23_3` | Opcional · DNP |
| R1 | 1 | 45,3 kΩ ±0,1% | `R_0603_1608` | Yageo RT0603BRD0745K3L |
| R2 | 1 | 1,62 kΩ ±0,1% | `R_0603_1608` | Yageo RT0603BRD071K62L |
| R3 | 1 | 4,42 kΩ ±0,1% | `R_0603_1608` | Yageo RT0603BRD074K42L |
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
| RPU1, RPU2 | 2 | 4.7 k 1% DNP IF MODULE PULLUP | `R_0603_1608` | Validar pull-ups do OLED |
| RSH1 | 1 | 50 mOhm 1% 1 W 2512 | `R_2512_6432` | Candidato |
| RVIN1 | 1 | 49.9 k 0.1% | `R_0603_1608` | Candidato |
| RVIN2 | 1 | 4.99 k 0.1% | `R_0603_1608` | Candidato |
| RVIN3 | 1 | 10.0 k 0.1% | `R_0603_1608` | Candidato |
| SW1 | 1 | MENU MOMENTARY NO | `SW_TACT_6X6_4P_PROVISIONAL` | Alps Alpine SKHHAJA010 selecionado para a revisão do footprint |
| SW2 | 1 | REARM MOMENTARY NO | `SW_TACT_6X6_4P_PROVISIONAL` | Alps Alpine SKHHAJA010 selecionado para a revisão do footprint |
| SW3 | 1 | 0.5 A / 1.5 A SELECT | `HDR_1X2_P2.54_PROVISIONAL` | Conferir exemplar |
| TP1 | 1 | VIN_FUSED | `TESTPOINT_P1.6` | Candidato |
| TP2 | 1 | VOUT | `TESTPOINT_P1.6` | Candidato |
| TP3 | 1 | 3V3 | `TESTPOINT_P1.6` | Candidato |
| TP4 | 1 | GND | `TESTPOINT_P1.6` | Candidato |
| TP5 | 1 | I2C_SCL | `TESTPOINT_P1.6` | Candidato |
| TP6 | 1 | I2C_SDA | `TESTPOINT_P1.6` | Candidato |
| TP7 | 1 | LOAD_EN | `TESTPOINT_P1.6` | Candidato |
| TP8 | 1 | EFUSE_PG | `TESTPOINT_P1.6` | Candidato |
| TP9 | 1 | SHUNT_P | `TESTPOINT_P1.6` | Candidato |
| TP10 | 1 | SHUNT_N | `TESTPOINT_P1.6` | Candidato |
| U1 | 1 | BLACK PILL STM32F411CEU6 | `WEACT_BLACKPILL_V3_DIP40_SWD_REF` | Conferir exemplar |
| U2 | 1 | TPS259474LRPW | `RPW0010A-MFG` | Candidato |
| U3 | 1 | INA219BIDCNR | `DCN_8_TI` | Candidato |
| U4 | 1 | TMUX1511PWR | `TI_PW0014A_TSSOP14` | Candidato |

DNP indica item previsto no CAD com montagem opcional.
C3 usa o código TDK C2012X7R1H475K125AE. Em R5, a especificação de montagem segue o campo **Comment** do esquemático e vale 6,65 kΩ ±1%.

R1 a R3 devem usar 0603, 0,1 W, tolerância de 0,1% e coeficiente térmico de até ±25 ppm/°C. Os códigos acima seguem a série RT. [Série RT da Yageo](https://yageogroup.com/content/datasheet/asset/file/PYU-RT_1-TO-0-01_ROHS_L) · [Cálculo do divisor](Auditoria_Requisitos_e_Calculos_Rev04.md#limiar-de-entrada)

As escolhas e restrições mecânicas acima estão detalhadas na auditoria de montagem, incluindo a incompatibilidade de SW1/SW2. [Auditoria de montagem e componentes](Auditoria_Montagem_Rev05J.md)

# eFuse STM32 - Matriz de símbolos e footprints Rev. 0.4

Data: 2026-11-30
Objetivo: orientar a substituição dos símbolos-caixa do protótipo por componentes de biblioteca verificáveis antes do ERC e do layout.

## Footprints que podem ser congelados sem os módulos físicos

| Referência | MPN/valor | Símbolo elétrico a conferir | Footprint recomendado | Estado |
|---|---|---|---|---|
| U2 | TPS259474LRPWR | Pinagem RPW 1 a 10 conforme datasheet TI | `RPW0010A-MFG`, VQFN-HR-10, 2,0 x 2,0 mm, passo 0,45 mm, extraído do projeto oficial TI TIDA-010231 | Integrado; congelável após revisão independente do padstack e da pasta |
| U3 | INA219BIDCNR | DCN: 1 IN+, 2 IN-, 3 GND, 4 VS, 5 SCL, 6 SDA, 7 A0, 8 A1 | DCN/R-PDSO-G8: pads 0,45 x 1,10 mm, passo 0,65 mm e 2,60 mm entre fileiras, conforme desenho 4211034/C | Congelável |
| RSH1 | WSL2512R0500FEA | Resistor de quatro nós lógicos ou dois terminais com derivações Kelvin explícitas | 2512 / 6432 métrico, land pattern Vishay | Congelável; revisar Kelvin |
| Q1, Q3 | MMBT3904-7-F | 1 B, 2 E, 3 C | SOT-23-3 | Congelável |
| Q2 | 2N7002K-7 | 1 G, 2 S, 3 D | SOT-23-3 | Congelável |
| D1 | SMBJ14A | TVS unidirecional; banda no cátodo | SMB / DO-214AA | Congelável após escolher fabricante exato |
| D2, D3 | BAT54WS-7-F | 1 A, 2 K; banda no cátodo | SOD-323 | Congelável |
| D4 | SS34-E3/57T | Ânodo em GND, cátodo em VOUT | `SMC_DO214AB` | Modelo associado; congelável após confirmar motor escovado e MPN |
| R1-R5, RILM, RPG, RB1, RBE1, RG1, RPU1-2, RADC1-3, RLED1-2, RBTN1-2, RSEL, RBZ | Valores da BOM | Resistor passivo | 0603 / 1608 métrico | Congelável |
| CIT, CDV | 2,2 nF e 3,3 nF C0G | Capacitor não polarizado | 0603 / 1608 métrico | Congelável |
| C1, C4, C6, CADC, CBTN1, CBTN2 | Valores da BOM | Capacitor não polarizado | 0603 / 1608 métrico | Congelável; C1 deve ter rating de 25 V |
| C7 | 10 µF, 6,3 V X7R | Capacitor não polarizado | 0805 / 2012 métrico | Congelável após conferir derating |
| J5 | UART | Header 1 x 3 | Passo 2,54 mm, THT | Congelável se houver espaço |
| J6 | SWD | Header 1 x 5 | Passo 2,54 mm, THT, preferencialmente chaveado/identificado | Congelável se houver espaço |

## Footprints que continuam dependentes de decisão ou medição

| Referência | Motivo | Dado necessário |
|---|---|---|
| U1 Black Pill | Usa `WEACT_BLACKPILL_V3_DIP40_SWD_REF`, baseado na referencia oficial WeAct V3.x: 52,38 x 20,78 mm, 2 x 20 pinos em passo 2,54 mm e 15,24 mm entre fileiras. Revisoes fisicas ainda podem variar | Confirmar revisao, dimensoes, posicao do USB/botoes e ordem impressa dos pinos do exemplar comprado |
| DS1 OLED SSD1306 | Usa `HDR_1X4_P2.54_PROVISIONAL`; a ordem GND/VCC/SCL/SDA, furação e contorno variam | Confirmar dimensões, furação, posição da tela e ordem marcada dos quatro pinos |
| C2, C5 | Usam `CAP_RADIAL_D6.3_P2.5_PROVISIONAL`; 47 µF/25 V pode ser eletrolítico, polímero ou MLCC | Confirmar tecnologia, MPN, diâmetro/altura ou case SMD e ESR |
| F1 | Usa `FUSE_5X20_P22.5_PROVISIONAL`; a curva tempo-corrente precisa ser coordenada com motor e eFuse | Corrente de partida, corrente de rotor bloqueado, tipo de montagem e capacidade de interrupção DC |
| J1, J2 | Usam `TB_2P_P5.08_PROVISIONAL`; o borne final depende de cabo, corrente e mecânica | Bitola do cabo, passo, orientação e fabricante |
| SW1, SW2, SW3 | Usam `SW_TACT_6X6_4P_PROVISIONAL`; altura e interface ainda não definidas | Tipo THT/SMD, altura do atuador e acesso no gabinete |
| LED1, LED2 | Usam `LED_0603_A1_K2_PROVISIONAL`; podem ser LEDs de placa ou painel | Confirmar THT/SMD, cor, intensidade, altura e interface mecânica |
| BZ1 | Usa `BUZZER_D12_P7.6_PROVISIONAL`; função opcional | Confirmar necessidade, tensão, corrente, diâmetro e passo |
| TP1-TP10 | Depende de montagem manual ou teste com pogo pin | Tipo de ponta, diâmetro e área livre necessária |
| MH1-MH4 | O contorno 100 x 80 mm é preliminar | Gabinete, espaçadores, distância às bordas e parafuso real |

## Procedimento de substituição no Altium

O pacote inclui `tools/Generate_eFuse_Libraries.pas`. Ele gera 14 símbolos e 21 footprints intencionais, dos quais oito são explicitamente provisórios. O footprint `DCN_8_TI` foi associado ao INA219BIDCNR, `WEACT_BLACKPILL_V3_DIP40_SWD_REF` foi associado a U1 e o TPS259474L está associado ao footprint oficial `RPW0010A-MFG` da biblioteca separada `TI_RPW0010A_Official.PcbLib`.

### Decisão para os dois CIs TI

- U2 será comprado pelo código completo `TPS259474LRPWR` ou `TPS259474LRPWT`; `TPS259474LRPW` é o código-base sem sufixo de embalagem. O encapsulamento é RPW0010A, VQFN-HR de 10 terminais, 2,0 x 2,0 mm e passo de 0,45 mm.
- O footprint RPW usa terras HotRod incomuns, inclusive pads centrais 5 e 6 e geometria de pasta específica. Não será aproximado por um QFN genérico. A importação deve ser comparada ao exemplo de placa 4225183/A; para produção, a fábrica deve revisar a redução de pasta indicada pela TI.
- O footprint incorporado veio do projeto de referência oficial TI TIDA-010231; não depende mais de login no Ultra Librarian. O procedimento em `Procedimento_Importar_TPS259474_RPW_Rev04.md` foi mantido como trilha de auditoria e alternativa de reimportação.
- U3 será o CI nu `INA219BIDCNR`, não um breakout desconhecido. O footprint DCN oficial pode ser desenhado de forma determinística: oito pads de 0,45 x 1,10 mm, passo de 0,65 mm e 2,60 mm entre os centros das fileiras. Máscara não definida pelo solder mask, com expansão nominal de 0,05 mm sujeita à capacidade da fábrica.
- A alternativa de usar um módulo INA219 pronto permanece possível apenas como variante de montagem; ela exige pinagem, dimensões, shunt existente e endereço I2C do módulo real.

1. Executar `Procedimento_Gerar_Bibliotecas_Rev04.md` para criar `libraries/eFuse_STM32_Standard.SchLib` e `libraries/eFuse_STM32_Standard.PcbLib`.
2. Para cada MPN congelável, obter o modelo pelo Manufacturer Part Search ou desenhar a partir do datasheet oficial.
3. Conferir manualmente número do pino, nome elétrico, orientação, polaridade e desenho top-view. Não confiar apenas no nome do componente importado.
4. Definir corretamente os tipos elétricos: power input/output, open-drain, analog input/output, passive e ground. Não manter todos como passivos.
5. Associar somente um footprint aprovado a cada componente e registrar o nome da biblioteca na BOM.
6. Substituir o componente-caixa preservando designador e nomes das redes. Usar a matriz acima como revisão cruzada.
7. Compilar e resolver o ERC. Avisos intencionais devem receber justificativa escrita; não mascarar conflitos reais alterando pinos para `Passive`.
8. A ECO preliminar ja foi gerada e executada com todos os componentes associados a modelos. Antes do posicionamento final, confirmar os modelos dependentes do exemplar fisico.
9. U1 pode apoiar o posicionamento preliminar com a referencia WeAct V3.x, mas nao autoriza fabricacao ate a revisao fisica ser confirmada. Os modelos marcados `PROVISIONAL` possuem a mesma restricao.

Os footprints gerados por script são ponto de partida editável e precisam da revisão dimensional indicada na tabela. A execução do gerador não equivale à liberação para fabricação.

## Revisão obrigatória antes da ECO

- [ ] U2 pinagem e pad 1 conferidos contra TPS25947 Rev. C.
- [x] U3 DCN conferido contra INA219 e inspecionado no editor PCB Library.
- [ ] Q1/Q3 e Q2 conferidos contra datasheets do fabricante selecionado.
- [ ] D1-D4 com banda/cátodo coerentes no símbolo, footprint e serigrafia.
- [ ] RSH1 possui derivações Kelvin independentes do caminho de corrente.
- [ ] Pull-ups I2C marcados como DNP se já existirem nos módulos.
- [ ] Conectores J1/J2/J5/J6 mostram ordem dos pinos na serigrafia.
- [ ] U1 e DS1 permanecem bloqueados se as medidas não estiverem preenchidas.
- [x] U2 associado ao footprint oficial `RPW0010A-MFG`, sem substituição por QFN genérico.
- [ ] Padstack, máscara e pasta de U2 conferidos independentemente com o desenho 4225183/A e com a capacidade da fábrica.
- [x] U3 conferido com pads 0,45 x 1,10 mm, passo 0,65 mm e 2,60 mm entre fileiras.

## Fontes primárias

- TPS25947: https://www.ti.com/lit/ds/symlink/tps25947.pdf
- INA219: https://www.ti.com/lit/ds/symlink/ina219.pdf
- BAT54WS: https://www.diodes.com/datasheet/download/BAT54WS.pdf
- SS34: https://www.vishay.com/docs/88751/ss32.pdf
- MMBT3904: https://www.diodes.com/datasheet/download/MMBT3904.pdf
- 2N7002K: https://www.diodes.com/datasheet/download/2N7002K.pdf

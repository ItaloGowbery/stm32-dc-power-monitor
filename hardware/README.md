# Hardware do monitor de energia DC

## Referência para o esquemático

A [lista de ligações](schematic/ligacoes.csv) descreve as redes da montagem atual com o botão em PA2 e os LEDs em PA0 e PA1. Os terminais são identificados por função ou pela inscrição no módulo. Confira a ordem física dos conectores, o espaçamento entre os pinos e as dimensões dos módulos antes de associar os footprints no KiCad.

| Referência | Componente ou conexão |
| --- | --- |
| U1 | Black Pill STM32F411CEU6. Use os pinos da lista de ligações. |
| U2 | Módulo INA219 com shunt `R100`; na última bancada respondeu em `0x41`. O firmware procura endereços de `0x40` a `0x4F`. |
| U3 | Módulo OLED SSD1306 I²C com endereço `0x3C` confirmado na bancada. |
| J1 / J2 | Entrada da fonte de 12 V e saída para o motor DC `FK-180SH-09450`, identificado pela marcação da carcaça. |
| J3 / J4 | Alimentação lógica de 3,3 V e conector SWD. `VTREF` informa a tensão da placa ao programador quando o programador tem essa entrada. |
| D1 | Diodo de roda livre para operação em um sentido. Candidato: Schottky `1N5819` de 1 A e 40 V. Cátodo em `MOTOR_POS` e ânodo em `GND`, junto ao motor ou à saída da placa. Confirme a escolha no ensaio de partida e desligamento. |
| D2 / D3 e R1 / R2 | LED verde e LED vermelho, cada um com resistor de 330 Ω em série. |
| R3 / R4 | Pull-ups previstos a 3,3 V. Determine se devem ser montados após verificar os resistores dos módulos e medir a subida em SDA e SCL. |
| SW1 / TP1 / TP2 | Botão para GND e pontos de teste para SCL e SDA. Use GND próximo como referência de medição. |

O percurso de potência é `J1 +12V → VIN+ do INA219 → shunt → VIN− → J2 motor+ → motor → GND`. Mantenha o retorno do motor curto e ligado diretamente ao retorno da fonte. Alimente STM32, INA219 e OLED pela mesma rede de 3,3 V, com GND comum. Se o ST-Link for a fonte de 3,3 V, confirme que o pino do seu exemplar é uma saída adequada para toda a lógica e use apenas essa fonte. [INA219](https://www.ti.com/lit/ds/symlink/ina219.pdf) · [ST-Link V2](https://www.st.com/resource/en/user_manual/dm00026748-st-link-v2-in-circuit-debugger-programmer-for-stm8-and-stm32-stmicroelectronics.pdf)

Para a referência `FK-180SH-09450` a 12 V, o catálogo indica **21 mA sem carga**, **82 mA no ponto de máxima eficiência** e **320 mA com o eixo bloqueado**. Use 320 mA como referência inicial de projeto e confirme o pico de partida com a fonte de bancada limitada, sem travar o eixo. A 320 mA, o shunt `R100` tem queda teórica de **32 mV** e dissipa cerca de **10 mW**. A capacidade do módulo e dos conectores e a escolha de D1 ainda devem ser conferidas na montagem. [Catálogo Mabuchi, modelo FK-180SH-09450](https://www.quartz1.com/price/PIC/240N0014520.pdf#page=55) · [Datasheet 1N5819](https://www.onsemi.com/download/data-sheet/pdf/1n5817-d.pdf)

## Fechamento do layout

1. No KiCad, desenhe o esquemático com a lista de ligações. Confira redes, polaridade dos LEDs e do diodo, numeração dos pinos e orientação dos módulos. Rode o ERC, associe os footprints e use **Atualizar PCB a partir do esquemático** (`F8`). [Editor de esquemáticos do KiCad](https://docs.kicad.org/10.0/en/eeschema/eeschema.html#update-pcb-from-schematic-forward-annotation)
2. Confirme corrente nominal e de partida do motor, capacidade do módulo INA219, shunt, proteção e conectores. Com o shunt nominal de 0,1 Ω, calcule a dissipação por `P = I² × 0,1 Ω`. Dimensione as trilhas de potência para a corrente prevista e para a espessura de cobre do fabricante. Mantenha SDA e SCL curtas, com retorno de terra e afastadas do caminho do motor.
3. Revise o layout mecanicamente com os módulos reais e rode o DRC. Guarde os arquivos `.kicad_pro`, `.kicad_sch` e `.kicad_pcb`, além das bibliotecas locais usadas pelo projeto. Exporte o esquemático em PDF e o pacote de fabricação pedido na seção 3.3, incluindo Gerbers e furação quando exigidos. [Editor de PCB do KiCad](https://docs.kicad.org/10.0/en/pcbnew/pcbnew.html#generating-outputs)

As ligações da montagem atual estão documentadas. O projeto editável do KiCad será refeito por Ítalo. O layout depende dos footprints dos módulos reais e da definição do circuito de potência. O [relatório de validação](../docs/relatorio.md) reúne os ensaios disponíveis.

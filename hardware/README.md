# Hardware do monitor de energia DC

## Referência para o esquemático

A [lista de ligações](schematic/ligacoes.csv) descreve as redes da montagem atual com o botão em PA2 e os LEDs em PA0 e PA1. Os terminais são identificados por função ou pela inscrição no módulo. Confira a ordem física dos conectores, o espaçamento entre os pinos e as dimensões dos módulos antes de associar os footprints no KiCad.

| Referência | Componente ou conexão |
| --- | --- |
| U1 | Black Pill STM32F411CEU6. Use os pinos da lista de ligações. |
| U2 | Módulo INA219 com shunt `R100` e endereço `0x40` confirmado na bancada. |
| U3 | Módulo OLED SSD1306 I²C com endereço `0x3C` confirmado na bancada. |
| J1 / J2 | Entrada da fonte de 12 V e saída para o motor. Dimensione os dois conectores para a corrente do motor. |
| J3 / J4 | Alimentação lógica de 3,3 V e conector SWD. `VTREF` informa a tensão da placa ao programador quando o programador tem essa entrada. |
| D1 | Posição prevista para o diodo de roda livre. Cátodo em `MOTOR_POS`, ânodo em `GND`. Escolha o componente após confirmar a corrente e a comutação do motor. |
| D2 / D3 e R1 / R2 | LED verde e LED vermelho, cada um com resistor de 330 Ω em série. |
| R3 / R4 | Pull-ups previstos a 3,3 V. Determine se devem ser montados após verificar os resistores dos módulos e medir a subida em SDA e SCL. |
| SW1 / TP1 / TP2 | Botão para GND e pontos de teste para SCL e SDA. Use GND próximo como referência de medição. |

O percurso de potência é `J1 +12V → VIN+ do INA219 → shunt → VIN− → J2 motor+ → motor → GND`. Mantenha o retorno do motor curto e ligado diretamente ao retorno da fonte. Alimente STM32, INA219 e OLED pela mesma rede de 3,3 V, com GND comum. Se o ST-Link for a fonte de 3,3 V, confirme que o pino do seu exemplar é uma saída adequada para toda a lógica e use apenas essa fonte. [INA219](https://www.ti.com/lit/ds/symlink/ina219.pdf) · [ST-Link V2](https://www.st.com/resource/en/user_manual/dm00026748-st-link-v2-in-circuit-debugger-programmer-for-stm8-and-stm32-stmicroelectronics.pdf)

## Fechamento do layout

1. No KiCad, desenhe o esquemático com a lista de ligações. Confira redes, polaridade dos LEDs e do diodo, numeração dos pinos e orientação dos módulos. Rode o ERC, associe os footprints e use **Atualizar PCB a partir do esquemático** (`F8`). [Editor de esquemáticos do KiCad](https://docs.kicad.org/10.0/en/eeschema/eeschema.html#update-pcb-from-schematic-forward-annotation)
2. Confirme corrente nominal e de partida do motor, capacidade do módulo INA219, shunt, proteção e conectores. Com o shunt nominal de 0,1 Ω, calcule a dissipação por `P = I² × 0,1 Ω`. Dimensione as trilhas de potência para a corrente prevista e para a espessura de cobre do fabricante. Mantenha SDA e SCL curtas, com retorno de terra e afastadas do caminho do motor.
3. Revise o layout mecanicamente com os módulos reais e rode o DRC. Guarde os arquivos `.kicad_pro`, `.kicad_sch` e `.kicad_pcb`, além das bibliotecas locais usadas pelo projeto. Exporte o esquemático em PDF e o pacote de fabricação pedido na seção 3.3, incluindo Gerbers e furação quando exigidos. [Editor de PCB do KiCad](https://docs.kicad.org/10.0/en/pcbnew/pcbnew.html#generating-outputs)

As ligações da montagem atual estão documentadas. O projeto editável do KiCad será refeito por Ítalo. O layout depende dos footprints dos módulos reais e da definição do circuito de potência. O [relatório de validação](../docs/relatorio.md) reúne os ensaios disponíveis.

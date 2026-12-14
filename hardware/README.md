# Hardware do monitor de energia DC

## Referência para o esquemático

Abra [`kicad/medidor_consumo.kicad_pro`](kicad/medidor_consumo.kicad_pro) no KiCad 10. O projeto contém o esquemático e uma PCB de **75 × 100 mm** para corrosão em uma única face. O roteamento está em `B.Cu` (lado de solda), com preenchimento de GND e sem vias ou jumpers. A largura mínima das trilhas é de 0,70 mm; `+12V_IN` e `MOTOR_POS` usam 1,25 mm. Entre redes diferentes, a folga é de pelo menos 0,70 mm junto ao GND e aos pads da Black Pill. Nos demais pontos, a regra geral é de 0,50 mm.

A [lista de ligações](schematic/ligacoes.csv) descreve as redes da montagem atual.

### Revisão para encaixe direto

Já foram aplicados os footprints de encaixe da Black Pill, do INA219 e do OLED.

- **Black Pill:** `Modulos:BlackPill_F411_2x20_P2.54mm` tem 40 furos de 1 mm em duas fileiras de 20, com passo de 2,54 mm e 15,24 mm entre fileiras. Os pinos laterais sem ligação elétrica também têm furo para encaixe. O conector SWD fica no próprio módulo e não tem furos na PCB do medidor. Visto de cima, com o USB à esquerda, o pino 1 é `PB12` e o 40 é `5V`. As ilhas laterais derivam do `Package_DIP:DIP-40_W15.24mm_LongPads` do [KiCad](https://www.kicad.org/libraries/license/). A vista 3D usa o [STEP oficial da WeAct v3.1](https://github.com/WeActStudio/WeActStudio.MiniSTM32F4x1/blob/master/Hardware/MiniF4x1Cx_V31_3D.step).
- **INA219:** o símbolo e o soquete nativo `Connector_PinSocket_2.54mm:PinSocket_1x06_P2.54mm_Vertical` seguem a ordem `1 VCC, 2 GND, 3 SCL, 4 SDA, 5 VIN−, 6 VIN+`. A vista 3D usa o STEP fornecido do Adafruit 904 STEMMA QT, alinhado ao soquete. A posição dos quatro furos de fixação do exemplar ainda precisa ser medida.
- **OLED:** a foto da montagem confirma `1 GND, 2 VDD, 3 SCK, 4 SDA` com a tela de frente e o conector no topo. `VDD` liga a 3,3 V e `SCK` a `I2C1_SCL`. Para o passo de 2,54 mm da protoboard, o soquete nativo é `Connector_PinSocket_2.54mm:PinSocket_1x04_P2.54mm_Vertical`. O [STEP de 0,96″ no GrabCAD](https://grabcad.com/library/display-oled-0-96-128x64-i2c-1) é uma referência; os quatro furos de fixação ficam pendentes de medida.
- **Botão:** `Button_Switch_THT:SW_PUSH_6mm_H5mm`, corpo de 6 × 6 mm e quatro furos de 1,1 mm no padrão de 6,5 × 4,5 mm do desenho fornecido. O par de pads `1` liga a `PA2` e o par `2` a `GND`.

### Modelos 3D

`kicad/Modelos3d/` reúne os modelos para a visualização da montagem. O OLED tem modelo simplificado; o botão usa o STEP nativo do KiCad. Os furos dos modelos 3D são visuais; os furos para fabricação são definidos pelos footprints na PCB.

Os STEP em `kicad/Modelos3d/KiCad/` vêm da [biblioteca oficial KiCad 10.0.7](https://gitlab.com/kicad/libraries/kicad-packages3D/-/tree/10.0.7), sob [CC BY-SA 4.0 com a exceção da biblioteca KiCad](https://www.kicad.org/libraries/license/). A variante verde do LED de 5 mm muda apenas a cor do modelo oficial. As dimensões de LEDs e bornes na vista 3D são referências até confirmar as peças compradas.

| Referência | Componente ou conexão |
| --- | --- |
| U1 | Black Pill STM32F411CEU6. Use os pinos da lista de ligações. |
| U2 | Módulo INA219 com shunt `R100`; na última bancada respondeu em `0x41`. O firmware procura endereços de `0x40` a `0x4F`. |
| U3 | Módulo OLED SSD1306 I²C com endereço `0x3C` confirmado na bancada. |
| J1 / J2 | Entrada da fonte de 12 V e saída para o motor DC `FK-180SH-09450`, identificado pela marcação da carcaça. |
| D1 | Diodo de roda livre para operação em um sentido. Candidato: Schottky `1N5819` de 1 A e 40 V. Cátodo em `MOTOR_POS` e ânodo em `GND`, junto ao motor ou à saída da placa. Confirme a escolha no ensaio de partida e desligamento. |
| D2 / D3 e R1 / R2 | LED verde e LED vermelho, cada um com resistor de 330 Ω em série. |
| SW1 / TP1 / TP2 | Botão para GND e pontos de teste para SCL e SDA. Use GND próximo como referência de medição. |

Para gravar e depurar, conecte o ST-Link diretamente ao conector SWD da Black Pill. A alimentação lógica entra pela Black Pill e a rede de 3,3 V alimenta também o INA219 e o OLED. O barramento I²C usa os pull-ups dos módulos; meça a subida dos sinais em TP1 e TP2.

O percurso de potência é `J1 +12V → VIN+ do INA219 → shunt → VIN− → J2 motor+ → motor → GND`. Mantenha o retorno do motor curto e ligado diretamente ao retorno da fonte. Alimente STM32, INA219 e OLED pela mesma rede de 3,3 V, com GND comum. Se o ST-Link for a fonte de 3,3 V, confirme que o pino do seu exemplar é uma saída adequada para toda a lógica e use apenas essa fonte. [INA219](https://www.ti.com/lit/ds/symlink/ina219.pdf) · [ST-Link V2](https://www.st.com/resource/en/user_manual/dm00026748-st-link-v2-in-circuit-debugger-programmer-for-stm8-and-stm32-stmicroelectronics.pdf)

Para a referência `FK-180SH-09450` a 12 V, o catálogo indica **21 mA sem carga**, **82 mA no ponto de máxima eficiência** e **320 mA com o eixo bloqueado**. Use 320 mA como referência inicial de projeto e confirme o pico de partida com a fonte de bancada limitada, sem travar o eixo. A 320 mA, o shunt `R100` tem queda teórica de **32 mV** e dissipa cerca de **10 mW**. A capacidade do módulo e dos conectores e a escolha de D1 ainda devem ser conferidas na montagem. [Catálogo Mabuchi, modelo FK-180SH-09450](https://www.quartz1.com/price/PIC/240N0014520.pdf#page=55) · [Datasheet 1N5819](https://www.onsemi.com/download/data-sheet/pdf/1n5817-d.pdf)

## Fechamento do layout

1. Confira a polaridade dos LEDs e de D1 e meça os componentes que vão entrar diretamente na placa: resistores axiais com passo de 7,62 mm, LEDs de 2,54 mm e D1 com passo de 10,16 mm. Confira também se os conectores de 5,08 mm, caso usados, encaixam nas ilhas correspondentes.
2. Confirme corrente nominal e de partida do motor, capacidade do módulo INA219, shunt, proteção e conectores. Com o shunt nominal de 0,1 Ω, calcule a dissipação por `P = I² × 0,1 Ω`. Dimensione as trilhas de potência para a corrente prevista e para a espessura de cobre do fabricante. Mantenha SDA e SCL curtas, com retorno de terra e afastadas do caminho do motor.
3. Para a máscara de corrosão, plote somente `B.Cu` em escala 1:1; use `Edge.Cuts` como referência de tamanho e corte. Confira em papel se o contorno mede 75 × 100 mm e se a orientação resultante após a transferência corresponde ao lado de solda. Exporte separadamente os arquivos que o enunciado pedir. [Editor de PCB do KiCad](https://docs.kicad.org/10.0/en/pcbnew/pcbnew.html#generating-outputs)

O ERC e o DRC com comparação entre esquemático e PCB não apontaram violações nem conexões pendentes no KiCad 10.0.7. O [relatório de validação](../docs/relatorio.md) reúne os ensaios físicos disponíveis.

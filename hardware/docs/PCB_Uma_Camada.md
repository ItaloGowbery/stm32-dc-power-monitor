# PCB de uma camada de cobre

A revisão de uma camada atende à alteração solicitada para o projeto. O cobre está na face inferior. A base editável reaproveita a Rev05N e contém os jumpers previstos no roteamento atual. Abra o arquivo de projeto principal pelo menu **File → Open Project** do Altium Designer. [Projeto de uma camada](../eFuse_STM32_Uma_Camada.PrjPcb) · [Lista completa de materiais](BOM_Engenharia_Uma_Camada.md)

## Estado do arquivo

- O empilhamento foi configurado e salvo no Altium Designer 26.10.1 com **Bottom Layer** como a única camada de sinal. A base retém o contorno de 100 × 80 mm, o substrato FR-4 e cobre nominal de 1 oz. Espessura e tolerâncias devem ser combinadas com quem fabricará a placa.
- A PCB tem 116 referências, 40 redes elétricas e 290 pontos de solda atribuídos no CAD. A furação inclui 164 furos metalizados e quatro furos mecânicos de 3,2 mm sem metalização. O cobre termina a 0,897 mm ou mais da borda dos furos mecânicos.
- Componentes de montagem em superfície ficam na face inferior. Os componentes de terminais passantes ficam na face superior, com solda no cobre inferior. A face superior também pode ter identificação das peças.
- A PCB tem 630 segmentos roteados na face inferior, um preenchimento de cobre ligado ao GND e zero vias. Os 39 jumpers de JP2 a JP40 têm fio isolado na face superior e dois pontos de solda no cobre inferior. Cada jumper tem o mesmo identificador no esquemático e na PCB.
- D4 foi posicionado junto a J2. As duas trilhas entre o diodo e os terminais de saída medem aproximadamente 5,7 mm cada. A largura dos trechos principais chega a 1,75 mm. As saídas estreitas dos pads de U2 ainda precisam ser conferidas com o processo de fabricação e no ensaio térmico.
- RILM e CDV foram aproximados de U2. A nova trilha entre RILM e o pino ILM mede cerca de 0,52 mm. A trilha de CDV até o trecho de saída do pino dVdt mede cerca de 2,85 mm. Os dois componentes retornam ao cobre ligado ao pino GND de U2. [Recomendações de layout do TPS25947, seção 8.4.1](https://www.ti.com/lit/ds/symlink/tps25947.pdf#page=63)
- A trilha de EN/UVLO entre os terminais de C2 usa 0,178 mm de largura ao longo de 3,43 mm. A regra de largura vale apenas para esse trecho. O espaçamento elétrico de 0,254 mm continua valendo na região. Inclua a passagem na conferência das tolerâncias do laboratório.
- O conector de programação J6 fica à esquerda da Black Pill, perto dos pinos de depuração. SWDIO, SWCLK e NRST foram roteados no cobre inferior. Confira o acesso do cabo de programação com o módulo e o conector montados.
- R2 e R3 ficam próximos de U2. A nova ligação de OVLO sai do pino de U2 por um trecho de 0,178 mm e segue pelas trilhas inferiores até o divisor. A alteração permitiu retirar JP1. O novo trajeto de JP2 preserva a conexão PGTH.
- CIT fica a 1,26 mm de trilha do pino ITIMER de U2 e retorna ao mesmo terra de U2. JP21 conecta o retorno do OLED ao terra comum. JP22 conecta ao terra o resistor RG1, que mantém o comando do motor em nível baixo durante a inicialização.
- JP23 liga o sinal de estado do eFuse (EFUSE_PG) ao STM32 e a TP8. O resistor RPG de 10 kΩ fornece o nível alto de 3,3 V. A trilha de 3,3 V até RPG foi estendida para se sobrepor à trilha principal e formar uma junção contínua no Gerber. Uma trilha de 5,16 mm conecta R3 ao cobre de terra comum depois do ajuste de posição de JP2.
- R4 e R5 foram aproximados do eFuse. R4 recebe a tensão de saída do eFuse por uma trilha de 1,43 mm. O percurso de JP2 mede 7,7 mm e liga o divisor de tensão R4/R5 ao pino PGTH. R5 retorna ao terra comum.
- JP25 leva a tensão do borne do motor ao divisor de leitura de RADC1. JP26 conecta a mesma saída aos pontos de teste TP2 e TP10, que já são interligados por JP24.
- JP27 leva a tensão após a proteção de entrada ao divisor RVIN1/RVIN2, que foi aproximado da chave analógica U4. A leitura chega ao pino PA2 do STM32 quando o firmware habilita U4. A calibração da leitura e dos limiares permanece para a bancada.
- JP28 conecta o seletor de corrente SW3 ao terra comum. O retorno do botão de rearme SW2 e o do transistor do buzzer Q3 também foram fechados. Perto de JP30, um ajuste na curva de EFUSE_PG ampliou a passagem de cobre que liga SW2 e CBTN2 ao GND. O buzzer continua opcional.
- JP29, JP30 e JP31 levam ao STM32 os sinais do menu, do rearme e do seletor de corrente. As trilhas passam pelo cobre inferior sob o módulo e chegam aos jumpers fora da área ocupada pela Black Pill.
- Os LEDs verde e vermelho e seus resistores foram colocados na face inferior, junto à fileira superior da Black Pill. PB8 e PB9 continuam ligados a LED1 e LED2, respectivamente. As duas ilhas de cada LED medem 0,8 × 0,8 mm, com 0,85 mm de vão. O pino 1 corresponde ao cátodo e liga ao GND. Confira a marca de polaridade e a visibilidade dos LEDs com a placa instalada. [LEDs na lista de materiais](BOM_Engenharia_Uma_Camada.md#interface-conectores-e-sinalização)

## Verificação do roteamento

O DRC do Altium 26.10.1 registrou zero violações e zero avisos nas regras de placa executadas. Uma conferência independente confirmou a continuidade das 40 redes no cobre e nos jumpers, o alinhamento dos 44 pads de U1 com a referência da WeAct e a correspondência entre o esquemático compilado e as redes da PCB. O comportamento do bloqueio durante a inicialização ainda depende do teste em bancada.

O barramento I²C liga STM32, INA219, OLED, resistores de pull-up e pontos de teste. Foram reposicionadas 38 inscrições e recortados três traços de contorno da serigrafia para liberar as regiões de solda. Também foi retirada uma ponta de trilha de 3,3 V sem ligação na extremidade. A continuidade do caminho principal e as duas trilhas de medição do INA219 até os terminais do shunt foram conferidas a partir dos arquivos da placa. [Montagem dos jumpers](BOM_Engenharia_Uma_Camada.md#jumpers-de-fio)

A compilação do esquemático preservou as ligações de todos os componentes da Rev05N e acrescentou os dois terminais de cada jumper à rede correspondente. Os 13 avisos de rede sem pino configurado como fonte estão explicados no mapa de pinagem. A saída permanece pendente de validação no protótipo. [Auditoria dos avisos](Pinagem_e_Estados.md#avisos-elétricos-do-esquemático)

## Arquivos de fabricação para revisão

O pacote CAM está disponível como pré-lançamento da revisão `4768b8b`. O ZIP contém Gerbers, furação Excellon, guia dos jumpers e a lista de somas SHA-256. A placa publicada tem o mesmo SHA-256 das cópias da PCB usadas para exportar os Gerbers e executar o DRC. [Baixar e conferir o pacote CAM](https://github.com/ItaloGowbery/stm32-dc-power-monitor/releases/tag/pcb-4768b8b-revisao-cam)

Os Gerbers exportados pelo Altium foram comparados com a PCB corrigida. O contorno fecha em 100 × 80 mm. Os 630 segmentos de trilha estão no cobre inferior. Os dois arquivos Excellon foram conferidos pelo diâmetro e pela posição de cada furo. A camada Mecânica 16 contém 117 segmentos de guia para os fios que precisam de um percurso definido.

| Arquivo | Uso |
| --- | --- |
| `.GBL` | Cobre inferior, única camada de cobre |
| `.GBS` | Máscara de solda inferior |
| `.GBO` e `.GTO` | Identificação das peças nas faces inferior e superior |
| `.GM1` | Contorno de corte da placa |
| `-Plated.TXT` | Furação metalizada dos componentes e jumpers |
| `-NonPlated.TXT` | Quatro furos de fixação de 3,2 mm |
| `.GM16` | Guia de montagem dos fios isolados na face superior |

Para reproduzir a saída, gere Gerber com aperturas incorporadas e furação NC Drill com arquivos separados por metalização. Use a mesma origem absoluta nos dois e mantenha a orientação das faces. Use o `.GM1` como contorno na conferência. Combine com o laboratório a espessura do substrato, a capacidade de metalizar e as tolerâncias do processo antes de encomendar a placa. [Furação no Altium](https://www.altium.com/documentation/altium-designer/pcb/pads-vias)

### Medidas para o laboratório

| Medida na saída de fabricação | Valor nominal |
| --- | --- |
| Largura dos oito trechos mais estreitos | 0,1778 mm |
| Menor distância entre zonas de cobre de redes diferentes | Aproximadamente 0,20 mm, perto de U2, U3 e U4 |
| Menor faixa de máscara entre aberturas distintas | Aproximadamente 0,20 mm, entre os pads 5 e 6 de U2 |
| Cobre entre o pad de gate e o pad de source mais próximo de Q4 | Aproximadamente 0,23 mm de separação |
| Menor margem radial de cobre ao redor de furo metalizado | Aproximadamente 0,35 mm, calculada com os diâmetros do arquivo de furação |

A conferência geométrica do Gerber preservou as 40 redes, com os jumpers previstos, nos cinco pontos testados de 0 a 0,075 mm de redução uniforme em cada borda de cobre. Confirme as tolerâncias reais com o laboratório. Em Q4, a abertura de máscara compartilhada entre o pad exposto e os terminais 5 a 8 corresponde ao mesmo dreno.

## Orientação da Black Pill

A revisão anterior tinha o footprint de U1 espelhado. A PCB e a biblioteca local usam a geometria corrigida dos 44 pinos. Na vista superior, com o USB-C à direita, o pino 1 (PB12) fica na fileira de cima e o pino 40 (5 V) na de baixo. A fileira SWD segue a ordem física da WeAct. Compare o exemplar físico com o desenho antes de soldar. [Footprint da WeAct](https://github.com/WeActStudio/WeActStudio.MiniSTM32F4x1/blob/6a7f7d434a9d6361f91590d4cdd16b4a70ce7513/Hardware/KiCAD/WeAct.pretty/WeAct-BlackPill_DIP-40_W15.24mm-SWD.kicad_mod) · [Diagrama de pinos da WeAct](https://github.com/WeActStudio/WeActStudio.MiniSTM32F4x1#pin-distribution-diagram)

Os jumpers JP34 a JP40 passam perto do módulo ou pelo espaço entre as fileiras de soquetes. Confirme a altura disponível sob a Black Pill e mantenha os fios isolados. Os furos de fixação têm centros a 5 mm das bordas, em um retângulo de 90 × 70 mm.

## Caminho de potência e referências de teste

- A fonte de 12 Vcc entra em J1. O positivo passa pelo fusível de 2 A F1, pelo MOSFET Q4 controlado por U5, pelo eFuse U2 e pelo resistor de medição RSH1 antes de chegar ao borne J2. D1 limita surtos na entrada. D4 recebe a corrente indutiva do motor no desligamento.
- O STM32 recebe alimentação por USB. O módulo deve manter LOAD_EN em nível baixo até concluir as verificações. Os limiares de alimentação propostos são 10,8 V para desarme e 11,4 V para rearme, com checagem no nó VIN_FUSED e calibração em bancada. Registre também a queda entre J1 e TP1. [Pinagem e estados](Pinagem_e_Estados.md)
- O shunt de 50 mΩ produz 25 mV a 0,5 A e 75 mV a 1,5 A. O valor inicial do registrador de calibração do INA219 é 8192 para uma escala de corrente de 100 µA por contagem. Use pares de trilhas de medição independentes das trilhas largas do motor. [Datasheet INA219](https://www.ti.com/lit/ds/symlink/ina219.pdf)
- No estágio de entrada, mantenha C8 e C9 próximos a U5. O fabricante especifica capacitância efetiva mínima de 22 nF para C8 e 100 nF para C9 nas condições de uso. [Datasheet LM74700-Q1](https://www.ti.com/lit/ds/symlink/lm74700-q1.pdf)

## Sequência para finalizar

1. Confirmar as dimensões e a ordem dos pinos da Black Pill e do OLED. Verificar a posição dos bornes, o acesso aos cabos e ao fusível F1 e a visibilidade dos LEDs. A montagem pode precisar de espaçadores para dar acesso à parte de baixo.
2. Confirmar a largura e a distância mínimas entre trilhas, os diâmetros de furo e o método de solda do laboratório. Os pads do eFuse U2 têm passo de 0,45 mm. Q4 tem aproximadamente 0,23 mm entre pads adjacentes de gate e source. Esses dois componentes precisam de atenção especial se a PCB for produzida por litografia e montada à mão. [Encapsulamento U2](https://www.ti.com/lit/ds/symlink/tps25947.pdf) · [Encapsulamento Q4](https://www.diodes.com/datasheet/download/DMT6007LFG.pdf)
3. Confira a posição dos 39 jumpers e o espaço para dobrar e soldar os fios. Verifique as folgas do módulo, do conector de programação e dos botões.
4. Revise no visualizador de fabricação o cobre inferior, o contorno e a furação. Após confirmar as dimensões das peças e as tolerâncias do laboratório, confira a orientação das faces e dos furos antes de encaminhar os arquivos para o protótipo. [Pilha de uma camada no Altium](https://www.altium.com/documentation/altium-designer/pcb/defining-layer-stack#defining-a-single-layer-pcb)
5. Meça a corrente do motor durante a partida e em funcionamento. Após a montagem, teste a placa com fonte limitada em corrente e carga de teste antes de conectar o motor. [Conferências físicas e validação de bancada](Validacao_de_Bancada.md)

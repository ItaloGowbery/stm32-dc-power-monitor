# PCB de uma camada de cobre

A revisão de uma camada atende à alteração solicitada para o projeto. O cobre está na face inferior. A base editável reaproveita a Rev05N e contém os jumpers previstos no roteamento atual. Abra o arquivo de projeto principal pelo menu **File → Open Project** do Altium Designer. [Projeto de uma camada](../eFuse_STM32_Uma_Camada.PrjPcb) · [Lista completa de materiais](BOM_Engenharia_Uma_Camada.md)

## Estado do arquivo

- O empilhamento foi configurado e salvo no Altium Designer 26.10.1 com **Bottom Layer** como a única camada de sinal. A base retém o contorno de 100 × 80 mm, o substrato FR-4 e cobre nominal de 1 oz. Espessura e tolerâncias devem ser combinadas com quem fabricará a placa.
- A PCB tem 104 referências, 40 redes elétricas atribuídas, 266 pontos de solda atribuídos a essas redes no CAD e quatro furos mecânicos. As linhas finas de conexão indicam as ligações pendentes.
- Componentes de montagem em superfície ficam na face inferior. Os componentes de terminais passantes ficam na face superior, com solda no cobre inferior. A face superior também pode ter identificação das peças.
- A PCB tem 560 segmentos roteados na face inferior, um preenchimento de cobre ligado ao GND e zero vias. O caminho principal entre a fonte e o motor continua conectado. Os 27 jumpers de JP2 a JP28 têm fio isolado na face superior e dois pontos de solda no cobre inferior. Cada jumper está associado ao mesmo identificador no esquemático e na PCB.
- D4 foi posicionado junto a J2. As duas trilhas entre o diodo e os terminais de saída medem aproximadamente 5,7 mm cada. A largura dos trechos principais chega a 1,75 mm. As saídas estreitas dos pads de U2 ainda precisam ser conferidas com o processo de fabricação e no ensaio térmico.
- RILM e CDV foram aproximados de U2. A nova trilha entre RILM e o pino ILM mede cerca de 0,52 mm. A trilha de CDV até o trecho de saída do pino dVdt mede cerca de 2,85 mm. Os dois componentes retornam ao cobre ligado ao pino GND de U2. [Recomendações de layout do TPS25947, seção 8.4.1](https://www.ti.com/lit/ds/symlink/tps25947.pdf#page=63)
- A trilha de EN/UVLO entre os terminais de C2 usa 0,178 mm de largura ao longo de 3,43 mm. A regra de largura vale apenas para esse trecho. O espaçamento elétrico de 0,254 mm continua valendo na região. Inclua a passagem na conferência das tolerâncias do laboratório.
- O conector de programação J6 fica à esquerda da Black Pill, perto dos pinos de depuração. SWDIO, SWCLK e NRST foram roteados no cobre inferior. Confira o acesso do cabo de programação com o módulo e o conector montados.
- R2 e R3 ficam próximos de U2. A nova ligação de OVLO sai do pino de U2 por um trecho de 0,178 mm e segue pelas trilhas inferiores até o divisor. A alteração permitiu retirar JP1. O novo trajeto de JP2 preserva a conexão PGTH.
- CIT fica a 1,26 mm de trilha do pino ITIMER de U2 e retorna ao mesmo terra de U2. JP21 conecta o retorno do OLED ao terra comum. JP22 conecta ao terra o resistor RG1, que mantém o comando do motor em nível baixo durante a inicialização.
- JP23 liga o sinal de estado do eFuse (EFUSE_PG) ao STM32 e a TP8. O resistor RPG de 10 kΩ fica no trecho do sinal que chega aos dois e fornece o nível alto de 3,3 V. Uma trilha de 5,16 mm conecta R3 ao cobre de terra comum depois do ajuste de posição de JP2.
- R4 e R5 foram aproximados do eFuse. R4 recebe a tensão de saída do eFuse por uma trilha de 1,43 mm. O percurso de JP2 mede 7,7 mm e liga o divisor de tensão R4/R5 ao pino PGTH. R5 retorna ao terra comum.
- JP25 leva a tensão do borne do motor ao divisor de leitura de RADC1. JP26 conecta a mesma saída aos pontos de teste TP2 e TP10, que já são interligados por JP24. O resistor RLED1 foi ligado ao anodo do LED verde. A ligação de comando desse LED ao STM32 ainda está pendente.
- JP27 leva a tensão após a proteção de entrada ao divisor RVIN1/RVIN2, que foi aproximado da chave analógica U4. A leitura chega ao pino PA2 do STM32 quando o firmware habilita U4. A calibração da leitura e dos limiares permanece para a bancada.
- JP28 conecta o seletor de corrente SW3 ao terra comum. O retorno do botão de rearme SW2 e o do transistor do buzzer Q3 também foram fechados. O buzzer continua opcional.

## Verificação do roteamento

Na reabertura do projeto, o DRC do Altium 26.10.1 registrou 5 conexões abertas, ante 10 na etapa anterior. A análise de continuidade confirmou todos os terminais de terra, as duas entradas de medição de tensão do STM32, os pontos TP2 e TP10, o divisor R4/R5, o sinal EFUSE_PG e toda a rede de 3,3 V. Também foram conferidos o temporizador ITIMER, o conector de programação J6 e o divisor de sobretensão. As redes de ajuste do limite de corrente e de rampa de partida estão fechadas. O cobre e JP15 conectam R1, R2, Q1 e o pino EN/UVLO. O comportamento do circuito de bloqueio durante a inicialização ainda depende do teste em bancada.

O barramento I²C liga STM32, INA219, OLED, resistores de pull-up e pontos de teste. Na reabertura dos arquivos, o DRC registrou 70 ocorrências de serigrafia sobre aberturas da máscara de solda e 23 entre elementos de serigrafia, com zero violações de curto, espaçamento elétrico, largura de trilha e largura da faixa de máscara entre aberturas. A continuidade do caminho principal e as duas trilhas de medição do INA219 até os terminais do shunt foram conferidas a partir dos arquivos da placa. [Montagem dos jumpers](BOM_Engenharia_Uma_Camada.md#jumpers-de-fio)

A compilação do esquemático preservou as ligações de todos os componentes da Rev05N e acrescentou os dois terminais de cada jumper à rede correspondente. Permanecem os 13 avisos de rede sem pino configurado como fonte. A saída permanece pendente de validação no protótipo.

## Caminho de potência e referências de teste

- A fonte de 12 Vcc entra em J1. O positivo passa pelo fusível de 2 A F1, pelo MOSFET Q4 controlado por U5, pelo eFuse U2 e pelo resistor de medição RSH1 antes de chegar ao borne J2. D1 limita surtos na entrada. D4 recebe a corrente indutiva do motor no desligamento.
- O STM32 recebe alimentação por USB. O módulo deve manter LOAD_EN em nível baixo até concluir as verificações. Os limiares de alimentação propostos são 10,8 V para desarme e 11,4 V para rearme, com checagem no nó VIN_FUSED e calibração em bancada. Registre também a queda entre J1 e TP1. [Pinagem e estados](Pinagem_e_Estados.md)
- O shunt de 50 mΩ produz 25 mV a 0,5 A e 75 mV a 1,5 A. O valor inicial do registrador de calibração do INA219 é 8192 para uma escala de corrente de 100 µA por contagem. Use pares de trilhas de medição independentes das trilhas largas do motor. [Datasheet INA219](https://www.ti.com/lit/ds/symlink/ina219.pdf)
- No estágio de entrada, mantenha C8 e C9 próximos a U5. O fabricante especifica capacitância efetiva mínima de 22 nF para C8 e 100 nF para C9 nas condições de uso. [Datasheet LM74700-Q1](https://www.ti.com/lit/ds/symlink/lm74700-q1.pdf)

## Sequência para finalizar

1. Confirmar as dimensões e a ordem dos pinos da Black Pill e do OLED. Verificar a posição dos bornes, o acesso aos cabos e ao fusível F1 e a visibilidade dos LEDs. A montagem pode precisar de espaçadores para dar acesso à parte de baixo.
2. Confirmar a largura e a distância mínimas entre trilhas, os diâmetros de furo e o método de solda do laboratório. Os pads do eFuse U2 têm passo de 0,45 mm. Q4 tem aproximadamente 0,23 mm entre pads adjacentes de gate e source. Esses dois componentes precisam de atenção especial se a PCB for produzida por litografia e montada à mão. [Encapsulamento U2](https://www.ti.com/lit/ds/symlink/tps25947.pdf) · [Encapsulamento Q4](https://www.diodes.com/datasheet/download/DMT6007LFG.pdf)
3. Feche os cinco sinais do STM32 para a interface. Faltam LED_OK, LED_FAULT, BTN_MENU, BTN_REARM e CURRENT_SEL. Preserve as duas trilhas de medição ligadas diretamente a RSH1 e confira o retorno do motor ao ajustar a distribuição de terra.
4. Confira a posição dos 27 jumpers e o espaço para dobrar e soldar o fio. Registre eventuais jumpers adicionais no esquemático, na PCB e na lista de materiais.
5. Ajuste a serigrafia e repita a verificação de regras do Altium. Confira a continuidade elétrica, o retorno do motor, os furos, as aberturas da máscara de solda e a orientação da montagem. Gere o arquivo de cobre inferior, o contorno e a furação da revisão de uma camada após fechar as verificações. [Pilha de uma camada no Altium](https://www.altium.com/documentation/altium-designer/pcb/defining-layer-stack#defining-a-single-layer-pcb)
6. Meça a corrente do motor durante a partida e em funcionamento. Após a montagem, teste a placa com fonte limitada em corrente e carga de teste antes de conectar o motor. [Conferências físicas e validação de bancada](Validacao_de_Bancada.md)

# Validação de bancada

## Conferências antes de fabricar

1. Na Black Pill, registre a ordem impressa dos pinos, o passo, a distância entre fileiras e o contorno. Na vista superior com o USB à direita, confira PB12 na fileira superior e 5 V na inferior, junto ao conector, conforme a referência WeAct V3. Compare a ordem da fileira SWD com o footprint corrigido. Teste os três encaixes a seco e confira o acesso ao USB e a folga sob o módulo para os fios. [Orientação de U1](PCB_Uma_Camada.md#orientação-da-black-pill) · [Barras e soquetes selecionados](BOM_Engenharia_Uma_Camada.md#encaixe-da-black-pill)
2. No OLED, registre a ordem dos pinos, o passo do conector, o contorno, os furos e a altura. Confirme alimentação de 3,3 V e identifique os pull-ups. [Como conferir o barramento do OLED](#como-conferir-o-barramento-do-oled)
3. Confirme o passo e a orientação dos bornes, a continuidade dos terminais dos botões e a visibilidade dos LEDs. Confira o espaço para cabos, troca de F1 e acesso à face inferior. Confira no gabinete os quatro centros de furação, a folga dos parafusos, a ventilação e a altura disponível.
4. Confirme com o laboratório o método de fabricação, a menor largura de trilha e a menor folga reproduzíveis, os diâmetros acabados dos furos metalizados e o processo de solda para U2 e Q4. Confira os furos nominais de 0,8 mm de U1 e de 1,0 mm dos conectores J5, J6 e SW3 com os terminais escolhidos. [PCB de uma camada](PCB_Uma_Camada.md)
5. Prenda o motor, meça o pico e a duração da partida com captura temporal e registre a corrente em vazio e sob carga normal. Use uma fonte limitada em corrente e registre seu limite para identificar medições afetadas pela fonte. Registre o modelo do motor, o tipo de acionamento e o comprimento dos cabos.

## Ensaios após montar

| Etapa | Verificação |
| --- | --- |
| Sem alimentação | Confira a polaridade de J1, J2, D1 a D4 e dos eletrolíticos. A faixa de cátodo de D2 deve ficar no lado ligado a 3,3 V e a de D3 no lado ligado a `VOUT_ADC`. Em LED1 e LED2, confira a marca do cátodo no pad 1, ligado ao GND. Verifique a orientação de U2, U5 e Q4, o fusível, a continuidade do retorno e a ausência de curtos entre as alimentações. Use o multímetro para conferir a continuidade de TP3 até o pad 1 de RPG e de GND até o retorno de SW2. Confirme que os botões fecham o contato apenas quando pressionados. |
| Somente USB | Verifique a alimentação de 3,3 V, LOAD_EN em nível baixo durante a inicialização, INA219 em 0x40, endereço do OLED, LEDs, botões, SWD e UART. |
| 12 V e carga desconectada | Com a fonte limitada em corrente, confirme a polaridade, VIN_F1 e VIN_FUSED. Confirme VOUT desabilitada em reset. Habilite por comando deliberado e compare a tensão de saída e PG com o esperado. |
| Carga resistiva | Aumente a corrente em etapas dentro da capacidade da bancada. Compare INA219 com instrumento de referência. Registre a queda em F1 e Q4 a frio e após aquecer. Verifique limiares, sinalização, desligamento e rearme manual. |
| Polaridade invertida | Use fonte isolada e limitada em corrente. Comece em baixa tensão com o motor desconectado e TP1 descarregado. Registre VIN_F1, TP1, VOUT e a corrente da fonte. Interrompa se houver limitação de corrente ou tensão negativa relevante em TP1. |
| Motor | Conecte o motor após passar pelas cargas resistivas. Registre partida, corrente sob carga, pico em TP1, comportamento do eFuse, indicação de falha e aquecimento. |

Use sonda diferencial ou instrumento isolado para medir diretamente entre os terminais do shunt. Ensaios de curto, rotor bloqueado ou reversão com capacitores carregados exigem procedimento e instrumentação próprios. Registre tensão, corrente, temperatura, forma de onda e resultado de cada etapa com a revisão da placa.

## Como conferir o barramento do OLED

1. **Identifique os pull-ups do módulo.** Com o OLED desenergizado e separado da placa, meça SCL–VCC e SDA–VCC no módulo. Confirme valores estáveis com as pontas do multímetro invertidas. Se a medição variar muito, siga as trilhas ou confira os resistores marcados no módulo. Alguns módulos ligam os pull-ups a uma alimentação interna. Confirme o destino de cada resistor antes de escolher RPU1 e RPU2.
2. **Comece só com o USB da Black Pill.** Mantenha a fonte de 12 V desligada. Verifique a alimentação e o nível alto de repouso de SCL e SDA. A 100 kHz, confirme resposta do INA219 em `0x40` e do OLED em `0x3C` ou `0x3D`. Registre o endereço que respondeu e a configuração dos resistores de cada linha.
3. **Meça com o módulo e o cabo finais.** Use pontas de osciloscópio em 10× com aterramento curto. Capture SCL em TP5 e SDA em TP6 durante uma leitura do INA219 e uma escrita no OLED. Confira também os dois sinais no conector do módulo. Em uma alimentação de 3,3 V, meça de 0,99 V a 2,31 V na subida e no sentido inverso na descida. Confira os limites de 300 ns e nível baixo de até 0,4 V, incluindo o ACK de cada dispositivo. Entre ajustes dos resistores, retire a alimentação. Registre as formas de onda e os valores montados. [Valores de referência](Pinagem_e_Estados.md#barramento-compartilhado-entre-ina219-e-oled)
4. **Confira o desarme com tráfego no display.** No ensaio com carga controlada, alterne as informações do OLED e aplique o degrau de corrente durante uma escrita no display. Capture a corrente, SCL, `LOAD_EN` e `VOUT`, repetindo a medição em diferentes momentos da atualização. Inclua conversões em que o STM32 consulta os registradores `0x04` ou `0x05` do INA219. Compare o maior atraso entre a corrente cruzar o limite e `LOAD_EN` baixar com os 10 ms do Documento Mestre. Registre também quando `VOUT` cai. Se o corte atrasar, reduza as escritas do OLED e confira a prioridade das leituras e o tempo limite do barramento com o responsável pelo firmware.

## Como conferir a interface e a energia

1. **Verifique as telas só com USB.** Confirme a resolução do módulo e grave a variante correspondente do perfil de bancada. Aguarde a inicialização e use SW1 para alternar entre as duas telas. A saída deve permanecer desligada sem alimentação em J1. Capture o boot e os eventos na UART. [Perfis e CSV](../../firmware/README.md#display-e-energia)
2. **Compare energia em carga estável.** Com o motor desconectado, use uma carga de teste já conferida e registre a potência de referência. Capture o CSV durante 10 minutos em `ON`, sem reset. Calcule a diferença do campo `e_uwh`, divida por 1.000.000 para obter Wh e compare com a potência média de referência em W multiplicada por 10/60 h. A meta inicial de T04 é ±5%. Confira a sequência de registros e a presença de lacunas antes de aceitar a comparação.
3. **Confira os estados durante a falha.** Valide LED vermelho, causa de falha no topo do OLED e registro `EVENT` no CSV. Após rearme manual, confirme que o total de energia foi preservado. Reinicie o STM32 e confira que a nova sessão começa com energia zero.

Use a ferramenta de análise para registrar o resultado de T04 a partir da UART e calcular o atraso de TP7 em T05 a partir das capturas do osciloscópio. [Formato dos arquivos e comandos](../../firmware/bench/README.md)

## Como conferir a precisão das leituras

1. **Confira a entrada antes de habilitar a carga.** Alimente a Black Pill por USB. Com a saída desabilitada, ajuste a fonte e meça TP1 em relação ao GND. Use dois pontos separados, como 10,0 V e 13,0 V em TP1, para ajustar ganho e offset de PA2. Mantenha `VIN_SENSE_EN` alto durante a leitura e aguarde pelo menos 4 ms desde a habilitação. Confira o ajuste em 10,8 V, 11,4 V e 12,0 V. Registre a referência estimada do ADC e as leituras brutas e corrigidas.
2. **Compare a saída e a corrente.** Habilite o modo de 1,5 A, conecte uma carga de teste sem motor e faça medidas estáveis em 0,25 A, 0,90 A e 1,40 A. Meça tensão entre os terminais de J2 e corrente em série com a carga ou com equipamento calibrado. Registre as leituras `VOUT` e corrente do INA219 e a leitura auxiliar calculada a partir de PA0, junto às referências. Registre também o valor de PA0 e do INA219 sem carga e depois do desligamento, usando o erro em volts ou ampères perto de zero.
3. **Repita em regime térmico.** Repita os pontos de medida após estabilização a 1,40 A, anotando a temperatura ambiente e a da região do shunt. O Documento Mestre propõe, no teste T03, uma diferença de até ±2% para a tensão e, para a corrente, o maior entre ±3% da referência e ±10 mA. Aplique esses limites aos valores do INA219 apresentados ao usuário e use PA0 para diagnosticar divergências. [Referências de precisão e escalas](Limites_da_Protecao.md#leitura-da-tensão-e-precisão)
4. **Salve e aplique a calibração do exemplar.** Use os pares de leituras da placa e dos instrumentos para gerar o perfil local. Após gravar, repita as conferências em pontos independentes e associe o relatório ao ID `cal=` da UART. [Geração do perfil e verificação após gravação](../../firmware/calibration/README.md)

## Como conferir os limites e o rearme

1. **Fixe a referência de tensão.** Para cada ajuste de fonte, anote a tensão no borne J1, em TP1 (`VIN_FUSED`) e a leitura de VIN do STM32. Com a saída desligada, compare esses dados em 10,8 V, 11,4 V e 12,0 V em TP1. [Referências calculadas](Limites_da_Protecao.md#tensão-e-sinal-de-saída-pronta)
2. **Teste o desarme com uma carga controlada.** A 12 V, faça um degrau de 0,40 para 0,60 A com o comando de 0,5 A e outro de 1,40 para 1,60 A com o comando de 1,5 A. Confirme o modo no registro UART. Dispare a captura pelo degrau de corrente e registre `LOAD_EN` (TP7) e VOUT (TP2). A meta inicial do Documento Mestre é corte por software em até 10 ms no degrau controlado. Os dois degraus verificam o comportamento. Para medir a tolerância do limiar, repita com passos menores ao redor de cada limite.
3. **Teste subtensão e rearme manual.** Com uma carga já verificada, reduza TP1 abaixo de 10,8 V. Eleve a tensão acima de 11,4 V e confirme que a saída continua desativada. Acione e solte REARME. Registre `LOAD_EN`, `EFUSE_PG` (TP8) e o tempo até estabilizar a saída. Repita com a falha mantida para confirmar que o comando de rearme não libera a carga.
4. **Caracterize o eFuse separadamente.** Use carga eletrônica e uma configuração de bancada com supervisão do laboratório para observar U2 com `LOAD_EN` mantido alto. Faça o ensaio de sobrecorrente em regime estável e registre o instante em que a corrente ultrapassa o limite, o corte em TP9 e a queda em TP2. Verifique se a fonte entrou em limitação. Com o motor desconectado e carga pequena, use uma rampa curta para observar os limiares de U2 em TP1. Para observar diretamente `EN_UVLO` ou `OVLO_NODE`, use uma ponta com impedância de entrada de pelo menos 10 MΩ. Volte a 12 V antes da tentativa de rearme. [Faixas calculadas e limites do ensaio](Limites_da_Protecao.md)
5. **Verifique perda de controle.** Com uma carga leve, faça reset do STM32 e repita retirando o USB, com a fonte de 12 V ainda ligada. Capture TP3 (3,3 V), TP7 e `EN_UVLO` em JP15 para conferir se o caminho de potência fica desabilitado, inclusive durante a descarga de C5. Com o IWDG habilitado, interrompa a renovação do temporizador em um ensaio controlado e observe o reset. Em todos os casos, verifique se a retomada aguarda um novo comando manual.
6. **Meça o motor depois dos ensaios anteriores.** Com o motor fixado, capture corrente de partida, duração do pico, menor tensão em TP1, subida de TP2 e tempo até PG. Se a saída cair, use a captura para comparar a corrente com o limite físico de U2 e verificar se o STM32 baixou `LOAD_EN`. [Partida e temporização de U2](Limites_da_Protecao.md#corrente-e-partida-do-motor)

### Medição de queda e temperatura a 1,5 A

Com a carga de teste em regime, meça primeiro a tensão nos dois bornes, sempre entre o positivo e o retorno do próprio borne. A diferença entre essas duas leituras é a queda total da placa. Meça também entre os dois terminais de GND de J2 e J1. Essa segunda leitura separa a contribuição do retorno. Compare a queda no shunt entre TP9 e TP10 com a referência de 75 mV. Se a queda total for maior que a esperada, meça entre os dois terminais de F1 e entre os pontos de cobre de entrada e saída de Q4. [Estimativa de queda e dissipação](Limites_da_Protecao.md#queda-de-tensão-e-aquecimento)

Registre a temperatura ambiente e a temperatura de F1, Q4, U2 e RSH1 desde o início até a estabilização. Use termopar isolado ou câmera térmica adequada a componentes pequenos. Para essa medição de regime, use um modo de teste supervisionado que mantenha a carga de 1,5 A sem disparar o limite de firmware. A leitura do shunt e a estabilidade da fonte devem acompanhar as temperaturas.

### Ficha de registro

Anote a revisão do projeto, a fonte e o seu limite de corrente, a carga, o modelo do motor, o comprimento dos cabos e os instrumentos usados. Associe cada captura à etapa correspondente.

| Verificação | Valor medido e evidência |
| --- | --- |
| TP1 e tensão lida em 10,8 V, 11,4 V e 12,0 V | |
| Tensão em J2 e corrente de referência, leituras INA219/PA0 e erros em cada ponto a frio e após aquecimento | |
| Desarme em 0,5 A e 1,5 A, tempo até `LOAD_EN` baixar | |
| Energia em 10 minutos, erro frente à referência e amostra do CSV | |
| Alternância das telas e desarme com escrita do OLED e UART ativa | |
| Subtensão, condição antes do rearme e resultado do comando | |
| Limite de corrente de U2, tempo até corte, estado da fonte | |
| Sobretensão em TP1 e tensão de recuperação | |
| Reset, perda do USB e IWDG, nível de `EN_UVLO` e tempo até desligar | |
| Pico de corrente do motor, duração, menor TP1, tempo até PG | |
| Temperatura ambiente, temperatura dos componentes e duração | |
| Queda total J1–J2, retorno GND, F1, Q4 e TP9–TP10 | |

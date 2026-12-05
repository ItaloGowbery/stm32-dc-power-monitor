# Validação de bancada

## Conferências antes de fabricar

1. Na Black Pill, registre a ordem impressa dos pinos, o passo, a distância entre fileiras e o contorno. Adote a vista superior com o USB para a esquerda. Confirme a posição e o acesso ao conector.
2. No OLED, registre a ordem dos pinos, o passo do conector, o contorno, os furos e a altura. Confirme alimentação de 3,3 V e meça os pull-ups do barramento com o módulo desenergizado.
3. Confirme o passo e a orientação dos bornes, a continuidade dos terminais dos botões e a visibilidade dos LEDs. Confira o espaço para cabos, troca de F1 e acesso à face inferior. Confira no gabinete os quatro centros de furação, a folga dos parafusos, a ventilação e a altura disponível.
4. Confirme com o laboratório o método de fabricação, a menor largura de trilha e a menor folga reproduzíveis, os diâmetros disponíveis e o processo de solda para U2 e Q4. [PCB de uma camada](PCB_Uma_Camada.md)
5. Prenda o motor, meça o pico e a duração da partida com captura temporal e registre a corrente em vazio e sob carga normal. Use uma fonte limitada em corrente e registre seu limite para identificar medições afetadas pela fonte. Registre o modelo do motor, o tipo de acionamento e o comprimento dos cabos.

## Ensaios após montar

| Etapa | Verificação |
| --- | --- |
| Sem alimentação | Confira a polaridade de J1, J2, D1, D4 e dos eletrolíticos. Em LED1 e LED2, confira a marca do cátodo no pad 1, ligado ao GND. Verifique a orientação de U2, U5 e Q4, o fusível, a continuidade do retorno e a ausência de curtos entre as alimentações. Confirme que os botões fecham o contato apenas quando pressionados. |
| Somente USB | Verifique a alimentação de 3,3 V, LOAD_EN em nível baixo durante a inicialização, INA219 em 0x40, endereço do OLED, LEDs, botões, SWD e UART. |
| 12 V e carga desconectada | Com a fonte limitada em corrente, confirme a polaridade, VIN_F1 e VIN_FUSED. Confirme VOUT desabilitada em reset. Habilite por comando deliberado e compare a tensão de saída e PG com o esperado. |
| Carga resistiva | Aumente a corrente em etapas dentro da capacidade da bancada. Compare INA219 com instrumento de referência. Registre a queda em F1 e Q4 a frio e após aquecer. Verifique limiares, sinalização, desligamento e rearme manual. |
| Polaridade invertida | Use fonte isolada e limitada em corrente. Comece em baixa tensão com o motor desconectado e TP1 descarregado. Registre VIN_F1, TP1, VOUT e a corrente da fonte. Interrompa se houver limitação de corrente ou tensão negativa relevante em TP1. |
| Motor | Conecte o motor após passar pelas cargas resistivas. Registre partida, corrente sob carga, pico em TP1, comportamento do eFuse, indicação de falha e aquecimento. |

Use sonda diferencial ou instrumento isolado para medir diretamente entre os terminais do shunt. Ensaios de curto, rotor bloqueado ou reversão com capacitores carregados exigem procedimento e instrumentação próprios. Registre tensão, corrente, temperatura, forma de onda e resultado de cada etapa com a revisão da placa.

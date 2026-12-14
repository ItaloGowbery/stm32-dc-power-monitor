# Monitor de Energia DC — relatório de validação

**Universidade Federal de Uberlândia — Sistemas Embarcados**

**Estado:** validação da protoboard em andamento. Ensaios iniciais com firmware `4a6b07f`. Revisão de tela bicolor em `2d64ef6`.

## Montagem e objetivo

O protótipo usa uma Black Pill STM32F411CEU6, um sensor INA219 com shunt `R100` (100 mΩ nominais) e um OLED SSD1306. O STM32 lê o sensor por I²C1 em PB6/PB7, calcula potência e acumula energia. PA0 e PA1 comandam os LEDs, e PA2 recebe o botão. Os primeiros ensaios foram feitos com o motor e a fonte de 12 V desconectados. O [diagrama de blocos e a pinagem](../README.md#hardware-e-firmware) identificam as conexões da protoboard.

**Entregáveis de hardware a inserir:** esquemático KiCad revisado, imagem do layout com versões identificadas e exportações exigidas pela seção 3.3 do enunciado. A [lista de ligações](../hardware/schematic/ligacoes.csv) é a referência para o novo esquemático.

## Resultados

| Ensaio | Resultado esperado | Resultado observado |
| --- | --- | --- |
| SWD e Flash | Reconhecimento do STM32 e Flash igual ao binário. | Cortex-M4 reconhecido pelo OpenOCD. A Flash do monitor R100, com 4.728 bytes de imagem, conferiu byte a byte. |
| GPIO dos LEDs | PA0 e PA1 alternam, com intervalo nominal de 500 ms. | Em quatro breakpoints consecutivos, `active_led`, `GPIOA_ODR` e `GPIOA_IDR` alternaram entre `0x1` e `0x2`. O intervalo ainda precisa ser medido. |
| Botão PA2 | Em repouso, `IDR2=1`. Ao GND, `IDR2=0`. Cada toque ou pressão longa aumenta somente o contador correspondente. | Modo de entrada e pull-up interno confirmados (`MODER2=0`, `PUPDR2=1`). No reteste inicial, `IDR2=0` e os contadores estavam zerados. Ítalo confirmou posteriormente a troca de tela na bancada. Falta registrar a zeragem com energia acumulada. |
| Endereços I²C | ACK do INA219 e do OLED. | SWD confirmou que o INA219 responde em `0x41` e o OLED em `0x3C`. O firmware busca o INA219 em `0x40`–`0x4F` e seleciona o endereço que responde. O barramento está configurado com `CR2=16`, `CCR=160` e `TRISE=17`, para aproximadamente 50 kHz. |
| Temporização I²C | Período de SCL em torno de 20 µs e tempo de subida de SDA e SCL de até 300 ns com o OLED conectado. | Capturas no osciloscópio pendentes. |
| Leitura do INA219 | Obter amostra válida e comparar com a referência na carga. | Sem carga, o monitor recebeu `INA219_OK`. Uma amostra registrou 816 mV no barramento e −10 µV no shunt, com corrente e potência arredondadas a zero. Falta comparar com instrumentos de referência. |
| Motor com fonte em 5 V | Com o negativo da fonte ligado ao GND comum, a tela deve indicar aproximadamente a tensão medida em `VIN−`. | A captura inicial, feita antes de ligar o negativo da fonte ao GND comum, registrou 0,788–0,856 V; esses dados são preservados como diagnóstico, não como validação de potência. Após unir os GNDs, o usuário confirmou que a tensão passou a corresponder ao multímetro. Após corrigir o endereço I²C, quatro amostras SWD válidas ficaram entre 4,992 e 5,040 V e entre 10 e 40 mA. O multímetro mediu 17 mA em série; ainda falta comparar leituras simultâneas. |
| Indicação de corrente alta | Verde abaixo de 320 mA e vermelho acima desse valor. | No STM32, amostras injetadas pelo GDB de 100 mA e 500 mA acionaram PA0 e PA1 com limiar de teste de 300 mA. O firmware agora usa 320 mA, valor de corrente de rotor bloqueado especificado para o FK-180SH-09450 a 12 V. A validação física dos LEDs e da corrente-limite ainda está pendente. |
| Energia | Uma carga de 6 W por 3,6 s fornece 0,006 Wh. | Resultado reproduzido em software. Medição de energia com carga estável pendente. |

[Evidências do GDB e do teste de energia](evidencias/gdb-bancada.txt) · [Captura bruta da etapa inicial de diagnóstico com fonte em 5 V](evidencias/motor-fonte-5v.csv)

## Capturas de SDA e SCL

Ligue os canais do osciloscópio a PB6 (SCL) e PB7 (SDA), com referência no GND comum. Capture uma transação do INA219 e outra do OLED com o monitor rodando sem motor. Identifique START, endereço de 7 bits, R/W, ACK/NACK, dados e STOP. Faça uma captura ampliada da borda de subida, com cursores e escalas visíveis.

| Captura | Arquivo | Medição |
| --- | --- | --- |
| Transação do INA219, endereço `0x41` | Pendente | Período e frequência de SCL |
| Transação do OLED, endereço `0x3C` | Pendente | Período e frequência de SCL |
| Bordas de subida | Pendente | Tempo de subida de SDA e de SCL |

## Validação com carga

Antes do motor, use uma carga resistiva compatível com a fonte limitada, o shunt e a potência dissipada. Anote a revisão da montagem, a resistência do shunt, os instrumentos e as condições de cada ponto. Compare primeiro com o multímetro e, em um ponto estável, compare a energia acumulada em cinco minutos com `V_ref × I_ref × 300 / 3600` em Wh. Verifique a indicação dos LEDs abaixo e acima do limiar padrão de alerta de 320 mA. Para o motor `FK-180SH-09450`, o catálogo indica 21 mA sem carga, 82 mA na eficiência máxima e 320 mA com rotor bloqueado a 12 V. O limiar é um alerta baseado nessa especificação, não uma proteção de desligamento; a leitura real do exemplar e a validação com carga ainda precisam ser registradas. [Catálogo Mabuchi](https://www.quartz1.com/price/PIC/240N0014520.pdf#page=55) · [Folha de dados FK-180SH](https://ksp-electronics.com/media/48192/fk-180sh.pdf#page=1)

| Ponto | V de referência | V no OLED | I de referência | I no OLED | Potência esperada | Potência no OLED |
| --- | --- | --- | --- | --- | --- | --- |
| 1 | Pendente | Pendente | Pendente | Pendente | Pendente | Pendente |
| 2 | Pendente | Pendente | Pendente | Pendente | Pendente | Pendente |
| 3 | Pendente | Pendente | Pendente | Pendente | Pendente | Pendente |

Critérios iniciais: tensão dentro de ±(2% da referência + 20 mV), corrente dentro de ±(5% da referência + 10 mA) e energia dentro de ±10% em um ponto de carga estável. Calcule os erros após registrar as leituras. Para o ensaio com o motor, confirme o dimensionamento do shunt, da proteção contra transientes e da alimentação para a corrente de partida.

## Conclusão parcial e contribuições

A bancada confirmou a comunicação SWD, a execução do firmware no STM32 e os endereços dos periféricos I²C. O cálculo de energia foi verificado em software. A coerência das medições com uma referência, a resposta a uma corrente real acima do limiar e a temporização elétrica do I²C ainda precisam ser demonstradas.

- **Paulo Antônio Deoterônio Mesquita — 12221EAU012.** Responsável por hardware, esquemático e layout. Registrar aqui as revisões e os arquivos entregues pelo integrante.
- **Ítalo Gowbery Mota Vieira — 12311EAU013.** Responsável por firmware e depuração. Registrar aqui as mudanças e as demonstrações individuais.
- **Júlio Cézar Benetti Andrade Ortelan — 12311EAU016.** Responsável pela validação e documentação. Registrar aqui as capturas e as medições realizadas pelo integrante.

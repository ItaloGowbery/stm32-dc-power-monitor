# Limites da proteção e referências para bancada

Os valores abaixo foram calculados com o esquemático da PCB de uma camada. Servem para conferir as primeiras medições com fonte ajustável e carga de teste. O **Documento Mestre** propõe os limites de corrente de 0,5 A e 1,5 A e o rearme manual. O **Plano Técnico** propõe desarme por subtensão abaixo de 10,8 V e habilitação a partir de 11,4 V. O hardware usa o TPS259474LRPWR para proteção independente do STM32. [Pinagem e estados](Pinagem_e_Estados.md)

## Tensão e sinal de saída pronta

| Medida | Valor típico calculado | Faixa calculada | Onde medir |
| --- | ---: | ---: | --- |
| Subida de entrada em que o UVLO permite ligar | 10,20 V | 9,96 a 10,49 V | TP1, `VIN_FUSED` |
| Descida de entrada em que o UVLO corta | 9,27 V | 9,05 a 9,58 V | TP1, `VIN_FUSED` |
| Subida de entrada em que o OVLO corta | 13,94 V | 13,62 a 14,32 V | TP1, `VIN_FUSED` |
| Descida de entrada em que o OVLO libera | 12,66 V | 12,38 a 13,08 V | TP1, `VIN_FUSED` |
| Tensão de saída necessária para PG subir, após a rampa | 9,68 V | 9,37 a 10,06 V | TP9, `VOUT_EFUSE` |
| Descida da saída em que PG fica baixo por subtensão de saída | 8,79 V | 8,53 a 9,18 V | TP9, `VOUT_EFUSE` |

UVLO é o corte por subtensão de U2. OVLO é o corte por sobretensão de U2. Os 10,8 V e 11,4 V do Plano Técnico são referências de firmware, medidas no TP1. Registre também a tensão no borne J1 para identificar quedas em F1, Q4 e nos cabos. O sinal `EFUSE_PG` em TP8 informa que a saída de U2 passou pela verificação de tensão e que a rampa terminou. O INA219 lê a tensão do borne de saída no lado oposto do shunt. [TPS25947, seções 6.5, 7.3.2, 7.3.3 e 7.3.11](https://www.ti.com/lit/gpn/tps25947)

Para reproduzir a tabela, use o divisor em série de 453 kΩ, 16,2 kΩ e 44,2 kΩ, todos de ±0,1%. R1 atende à recomendação de pelo menos 350 kΩ da TI para ligar a entrada ao pino EN/UVLO nas condições do projeto. Os três valores foram escolhidos para preservar a proporção do divisor. Com Q1 em corte e desprezando as fugas, os fatores de escala são `(R1 + R2 + R3)/(R2 + R3)` para UVLO e `(R1 + R2 + R3)/R3` para OVLO. O divisor de PG usa `1 + R4/R5`, com R4 de 47 kΩ e R5 de 6,65 kΩ, ambos de ±1%. Multiplique pelos limiares internos típicos de 1,20 V na subida e 1,09 V na descida. As faixas combinam os extremos dos resistores, dos limiares internos e das fugas de U2 na seção 6.5. Elas devem ser conferidas com a placa limpa, incluindo o efeito da fuga de Q1 e da montagem. [TPS25947, seções 6.1, 6.3 e 6.5](https://www.ti.com/lit/gpn/tps25947)

O ADC de entrada em PA2 lê cerca de 0,675 V quando TP1 está em 10,8 V, 0,713 V em 11,4 V e 0,750 V em 12,0 V. São valores de referência para verificar as leituras. O divisor, a chave U4 e CVIN1 dão uma constante de tempo aproximada de 0,312 ms com os valores nominais. Após acionar `VIN_SENSE_EN`, aguarde pelo menos 4 ms para a primeira leitura e calibre pela tensão medida em TP1. [TMUX1511](https://www.ti.com/lit/gpn/tmux1511)

## Leitura da tensão e precisão

| Leitura | Ponto real | Aplicação |
| --- | --- | --- |
| INA219, tensão de barramento | `VOUT` após o shunt, em TP2/TP10 e J2 | Tensão exibida e usada para calcular potência na carga. O registrador tem resolução de 4 mV. A ficha indica erro máximo de ±1% entre −25 °C e 85 °C, nas condições especificadas pela TI. |
| STM32, PA0 | `VOUT_ADC` a partir do divisor de `VOUT` | Leitura auxiliar do borne do motor e diagnóstico de concordância com o INA219. |
| STM32, PA2 | `VIN_ADC` a partir de `VIN_FUSED`, em TP1 | Decisão de subtensão de entrada pelo firmware, após calibração. |

O INA219 referencia a tensão a partir de IN−, ligado ao lado do shunt que alimenta a carga. [INA219, seções 7.5 e 8.1](https://www.ti.com/lit/ds/symlink/ina219.pdf)

Em PA0, RADC1 de 68 kΩ e RADC2 de 10 kΩ dão um fator nominal de 7,8 entre `VOUT_ADC` e o borne. A 12 V, o pino PA0 deve receber cerca de 1,538 V em regime. Só a tolerância de ±1% dos resistores pode deslocar a leitura calculada em até cerca de 1,76%. A resistência equivalente do divisor, em série com RADC3 de 1 kΩ, forma com CADC de 100 nF um filtro com constante de tempo de cerca de 0,97 ms. Após um degrau de `VOUT`, o erro devido ao filtro cai a 1% da amplitude do degrau em cerca de 4,5 ms.

D2 e D3 limitam excursões para as alimentações. A diferença entre suas correntes de fuga também desloca a leitura de PA0. Como exemplo, uma diferença de 2 µA deslocaria o pino em cerca de 19 mV, equivalentes a 0,15 V no borne. Os 2 µA da ficha de D2/D3 são especificados a 25 V reversos e 25 °C. A fuga real na placa depende das tensões, da temperatura e da montagem. [BAT54WS, características elétricas](https://www.diodes.com/datasheet/download/BAT54WSQ.pdf)

Em PA0 e PA2, use a referência real do ADC. Fixar 3,3 V no cálculo, se a referência variar ±5%, gera erro de escala de aproximadamente −4,8% a +5,3%. No STM32F411, estime `VDDA = 3,3 V × VREFIN_CAL / VREFINT_lido`, usando a calibração de fábrica em `0x1FFF7A2A` e leituras na mesma resolução. Para o canal interno VREFINT, a ST indica tempo de amostragem de pelo menos 10 µs e tempo de partida de até 10 µs. Ajuste o ganho de PA2 contra um multímetro em TP1 e confira os limiares de 10,8 V e 11,4 V em pontos distintos dos usados para ajustar. [STM32F411, tabelas 74 e 75](https://www.st.com/resource/en/datasheet/stm32f411ce.pdf) · [Comparação das leituras em bancada](Validacao_de_Bancada.md#como-conferir-a-precisao-das-leituras)

## Corrente e partida do motor

| Grandeza | Referência calculada ou indicada pelo fabricante |
| --- | --- |
| Desarme selecionado por SW3 | 0,5 A ou 1,5 A, a aplicar no firmware |
| Limite nominal de U2 com RILM de 1,65 kΩ | 2,03 A típico, de 1,80 a 2,20 A na tabela do fabricante. Com a tolerância de ±1% de RILM, a estimativa é de aproximadamente 1,78 a 2,22 A |
| Tempo ITIMER em regime, com CIT de 2,2 nF | 1,85 ms típico. Estimativa de 1,08 a 3,35 ms com CIT de ±5% e extremos internos |
| Rampa de U2 a 12 V, com CDV de 3,3 nF | Cerca de 0,61 V/ms. A TI mediu atraso típico de 2,35 ms e tempo de subida de 15,37 ms com 100 Ω e 1 µF |
| Corrente para carregar apenas C3, C4 e C5 | Cerca de 31 mA durante a rampa, usando os 51,8 µF nominais |

Para conferir o cálculo de ITIMER, multiplique o capacitor de 2,2 nF pela variação interna típica de 1,51 V e divida pela corrente típica de descarga de 1,8 µA. Na partida, U2 regula a corrente assim que ela atinge o limite ajustado por RILM. Em regime estável, uma sobrecorrente persistente abaixo da faixa de corte rápido pode desligar U2 ao fim do temporizador. O tempo real de subida depende da carga. Use o perfil de corrente e os sinais de controle para identificar o motivo de cada desligamento. [TPS25947, seções 6.5, 6.7 e 7.3.5](https://www.ti.com/lit/gpn/tps25947)

| Corrente pelo shunt de 50 mΩ | Tensão entre TP9 e TP10 | Potência no shunt |
| --- | ---: | ---: |
| 0,5 A | 25 mV | 12,5 mW |
| 1,5 A | 75 mV | 112,5 mW |
| 2,03 A | 101,5 mV | 206 mW |

Compare a leitura do INA219 com o instrumento de referência. O valor inicial de calibração de 8192 usa um passo de 100 µA e um shunt nominal de 50 mΩ. A escala assinada do registrador de corrente vai até 3,2767 A no sentido positivo. Para os ensaios em regime, use amostras novas e trate estouro de escala, erro de comunicação ou amostra expirada como medida inválida. Picos rápidos devem ser registrados pelo instrumento de bancada. [INA219, registradores e calibração](https://www.ti.com/lit/gpn/ina219)

Use inicialmente o ganho do INA219 para ±160 mV no shunt. Com 50 mΩ, isso corresponde a ±3,2 A nominais na entrada analógica. Uma faixa de ±80 mV chegaria ao fim por volta de 1,6 A, próxima do limite de 1,5 A e abaixo da proteção física de U2. O passo de 100 µA da configuração é a escala do registrador de corrente. O passo de 10 µV do conversor de shunt equivale a 0,2 mA em RSH1. A exatidão final também depende da tolerância, da temperatura e da montagem do shunt. [INA219, seções 7.5 e 8.5](https://www.ti.com/lit/gpn/ina219)

## Rearme e comportamento em falha

- `LOAD_EN` baixo deixa Q2 desligado e Q1 conduz para baixar `EN_UVLO`. O critério para verificar a limpeza de uma falha que U2 manteve travada é medir `EN_UVLO` abaixo de **0,45 V**, usando o menor limite de desligamento interno informado pela TI. Na bancada, confira esse nível em JP15 com TP1 estabilizado. Após voltar à condição normal, a carga aguarda um novo comando manual. [TPS25947, seções 6.5 e 7.3.9](https://www.ti.com/lit/gpn/tps25947)
- O firmware testa o INA219, a tensão e o estado da saída. PG informa o estado de tensão e partida de U2. A ocorrência de sobrecorrente deve ser identificada pela corrente medida, pela perda de tensão ou pelo ensaio dedicado, conforme a condição. O firmware mantém `LOAD_EN` baixo depois da falha, inclusive quando o próprio U2 já permite recuperar de subtensão ou sobretensão. [TPS25947, seções 7.3.9 e 7.3.11](https://www.ti.com/lit/gpn/tps25947)
- Depois de testar reset e desligamento do USB, faça o teste de travamento do programa com o IWDG do STM32 habilitado. Registre o tempo até `LOAD_EN` ficar baixo. O tempo máximo aceito deve considerar a variação do oscilador do temporizador. [Manual do STM32F411, seção 15.3](https://www.st.com/resource/en/reference_manual/rm0383-stm32f411xce-advanced-armbased-32bit-mcus-stmicroelectronics.pdf#page=419)

O diodo D1 limita surtos na entrada. A Littelfuse especifica até 23,2 V no pulso de referência do SMBJ14CA. U2 tem 23 V como máximo na faixa de operação e 28 V como limite absoluto. Os valores são de nós diferentes e o pulso depende da fonte e do cabo. Na verificação de transientes, capture a tensão em `VIN_F1` e em TP1. [SMBJ14CA](https://www.littelfuse.com/assetdocs/tvs-diodes-smbj-series-datasheet?assetguid=ba555e99-a12d-4f72-a0b6-86b06c67171e#page=2) · [Limites de U2](https://www.ti.com/lit/gpn/tps25947)

## Queda de tensão e aquecimento

A estimativa usa o Gerber do cobre inferior da revisão `ee587b6` e a furação correspondente. O modelo usa cobre de 35 µm a 20 °C e contatos ideais nas ilhas. A geometria das trilhas e do terra foi dividida em uma malha de resistências, com passos finais de 0,016 a 0,075 mm. O cálculo foi conferido com uma faixa retangular de resistência conhecida e repetido com malhas deslocadas. O total abaixo varia menos de 0,1 mΩ entre os dois resultados das malhas mais finas. A incerteza de fabricação, a montagem e a resistência dos terminais precisam ser medidas no protótipo. [Resistividade de referência do cobre, NIST](https://nvlpubs.nist.gov/nistpubs/Legacy/hb/nbshandbook100.pdf#page=46)

| Trecho de cobre | Resistência estimada | Queda estimada a 1,5 A |
| --- | ---: | ---: |
| J1 positivo até F1 | 1,1 mΩ | 1,7 mV |
| F1 até a entrada de Q4 | 1,0 mΩ | 1,5 mV |
| Saída de Q4 até o pino 5 de U2 | 6,2 mΩ | 9,2 mV |
| Pino 6 de U2 até RSH1 | 3,6 mΩ | 5,4 mV |
| RSH1 até J2 positivo | 2,2 mΩ | 3,2 mV |
| Retorno entre os pinos GND de J2 e J1 | 4,8 mΩ | 7,2 mV |
| **Cobre do circuito completo, calculado antes do arredondamento** | **18,8 mΩ** | **28 mV** |

A estimativa de dissipação no cobre é de aproximadamente 42 mW em 1,5 A. Se todo o cobre estivesse a 60 °C, a queda calculada subiria para cerca de 33 mV. Essa temperatura foi usada para avaliar a sensibilidade do cálculo. As duas ligações de potência perto dos pinos 5 e 6 de U2 têm trechos de 0,178 mm de largura e concentram parte da queda. Confira a fabricação e a soldagem nessa região. [Geometria e critérios de fabricação da placa](PCB_Uma_Camada.md)

No orçamento de queda total a 1,5 A, a referência de F1 é cerca de 77 mV ao estimar a partir dos 103 mV típicos da ficha em 2 A. Q4 contribui com cerca de 20 mV na regulação direta de U5. U2 contribui com cerca de 42 mV ao usar a resistência típica de 28,2 mΩ. O shunt contribui com 75 mV. A soma com o cobre resulta em cerca de **0,24 V e 0,36 W** no caminho completo. A queda real depende da unidade de F1, da temperatura, das soldas, dos bornes e dos cabos. [F1](https://www.schurter.com/en/datasheet/UMZ_250) · [U5](https://www.ti.com/lit/gpn/lm74700-q1) · [U2](https://www.ti.com/lit/gpn/tps25947)

A TI caracteriza a resistência térmica de U2 em placas de quatro camadas. Nesta placa de uma camada, registre a temperatura sobre U2 e nas proximidades das duas ligações estreitas, além de F1, Q4 e RSH1. Registre também a temperatura ambiente e a duração do ensaio. [TPS25947, seção 6.4](https://www.ti.com/lit/gpn/tps25947)

[Sequência de ensaio e ficha de registro](Validacao_de_Bancada.md)

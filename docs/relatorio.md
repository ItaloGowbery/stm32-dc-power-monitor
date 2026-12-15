# Monitor de energia DC para motor de 12 V

**Universidade Federal de Uberlândia — Sistemas Embarcados**

**Autores:** Ítalo Gowbery Mota Vieira (12311EAU013) — hardware e firmware; Júlio Cézar Benetti Andrade Ortelan (12311EAU016) — validação e documentação.

## Resumo

Este trabalho apresenta o desenvolvimento de um monitor de tensão, corrente, potência e energia para um motor de corrente contínua de 12 V. O sistema usa o microcontrolador STM32F411CEU6, o sensor INA219 e o display OLED SSD1306, integrados por um barramento I²C. O firmware foi escrito em C e configura os periféricos diretamente pelos registradores. A placa de circuito impresso foi projetada em uma face no KiCad e fabricada por transferência de toner e corrosão. Os ensaios incluíram depuração pela interface SWD, verificação da resposta do botão e registro individual dos sinais de relógio e dados por osciloscópio. No ensaio com alimentação do motor a 5 V, o monitor registrou tensões entre 4,992 e 5,040 V e correntes entre 10 e 40 mA. O teste em software para uma potência de 6 W aplicada por 3,6 s reproduziu 0,006 Wh. Os resultados documentam a integração entre o circuito, o firmware e a interface de usuário.

**Palavras-chave:** sistemas embarcados; medição de energia; barramento I²C; STM32; INA219.

## 1 INTRODUÇÃO

O acompanhamento do consumo elétrico de um motor de corrente contínua permite relacionar a tensão de alimentação à corrente de operação. A potência instantânea indica a demanda naquele momento, enquanto a energia acumulada indica o consumo ao longo do intervalo observado. O objetivo do projeto foi reunir essas quatro grandezas em um instrumento embarcado que também fornecesse indicação visual de alerta.

O STM32F411CEU6 foi escolhido por disponibilizar GPIO, I²C e depuração SWD no mesmo dispositivo (STMicroelectronics, 2024). O INA219 mede a tensão do barramento e a queda de tensão no resistor shunt, a partir da qual o firmware calcula a corrente (Texas Instruments, 2015). O OLED exibe as leituras; o botão permite alternar as telas e zerar o acumulador de energia.

O motor de referência é o FK-180SH-09450. A 12 V, o catálogo indica 21 mA sem carga, 82 mA no ponto de máxima eficiência e 320 mA com o rotor bloqueado (Mabuchi Motor, [2001]).

O firmware e os arquivos do KiCad estão disponíveis no repositório do projeto: [github.com/ItaloGowbery/stm32-dc-power-monitor](https://github.com/ItaloGowbery/stm32-dc-power-monitor).

## 2 DESENVOLVIMENTO

### 2.1 Montagem e arquitetura

O estágio de potência conduz a corrente da fonte, pelo shunt do INA219, até o motor. O terminal `VIN−` é o positivo do motor, e o retorno da fonte é comum à lógica de 3,3 V. A Figura 1 apresenta as ligações do monitor.

A placa de 75 × 100 mm foi projetada no KiCad, com roteamento apenas em `B.Cu`, preenchimento de GND e encaixe direto dos módulos. As trilhas têm largura mínima de 0,70 mm; as redes de potência usam 1,25 mm. A revisão exportada registrou zero violações no DRC e zero conexões pendentes. A fabricação usou uma máscara em escala 1:1 para transferência de toner e corrosão. O [projeto KiCad](../hardware/kicad/medidor_consumo.kicad_pro) e o [guia de hardware](../hardware/README.md) reúnem os arquivos da placa e da montagem.

### 2.2 Firmware e comunicação I²C

O INA219 e o SSD1306 compartilham PB6/SCL e PB7/SDA, com saídas de dreno aberto e pull-ups dos módulos a 3,3 V (NXP Semiconductors, 2021). O STM32 opera o I²C1 a 50 kHz nominais (`PCLK1=16 MHz`, `CCR=160`, `TRISE=17`), conforme a configuração de temporização descrita no manual de referência (STMicroelectronics, 2025). A leitura do INA219 escreve o ponteiro do registrador e recebe dois bytes em uma segunda transação. No OLED, o byte de controle distingue comandos de dados (Solomon Systech, 2008). Os endereços são tratados no firmware em 7 bits.

O firmware separa os drivers da aplicação. A corrente é obtida pela queda de tensão no shunt `R100` (100 mΩ nominais), a potência por `P = V × I` e a energia pela integração da potência em Wh. PA0 e PA1 acionam os LEDs verde e vermelho; o vermelho sinaliza falha do sensor ou corrente acima do limiar padrão de 100 mA. PA2 recebe o botão com pull-up interno: um toque curto alterna telas e uma pressão de cerca de 2 s zera o acumulador. O ST-Link V2 acessa o STM32 pelo conector SWD da Black Pill.

### 2.3 Diagrama do circuito

**Figura 1 — Ligações de potência, alimentação lógica, I²C e GPIO.**

![Diagrama de ligação entre fonte, motor, INA219, Black Pill, OLED, LEDs e botão](evidencias/projeto-kicad/diagrama-circuito.svg)

Fonte: elaboração própria (2026).

### 2.4 Registro fotográfico da fabricação

**Figura 2 — Máscara de toner transferida para a placa de cobre.**

![Máscara de toner na placa de cobre ao lado da impressão do layout](evidencias/fabricacao-pcb/20261213_191907.jpg)

Fonte: acervo do projeto (2026).

**Figura 3 — Face de cobre após a corrosão, com trilhas e furos visíveis.**

![Face de cobre da PCB após a corrosão](evidencias/fabricacao-pcb/20261214_000606.jpg)

Fonte: acervo do projeto (2026).

## 3 RESULTADOS E DISCUSSÃO

A Tabela 1 sintetiza as verificações do protótipo e distingue os dados obtidos em bancada dos testes com amostras injetadas e em software.

**Tabela 1 — Comparação entre resultados esperados e observados**

| Ensaio | Resultado esperado | Resultado observado |
| --- | --- | --- |
| SWD e Flash | Reconhecimento do STM32 e Flash igual ao binário. | Cortex-M4 reconhecido pelo OpenOCD. A Flash do monitor R100, com 4.728 bytes de imagem, conferiu byte a byte. |
| GPIO dos LEDs | PA0 e PA1 alternam no firmware de teste. | Em quatro paradas consecutivas no breakpoint, `active_led`, `GPIOA_ODR` e `GPIOA_IDR` alternaram entre `0x1` e `0x2`. |
| Botão PA2 | Um toque curto gera um evento e alterna a tela. | A bancada registrou a troca de tela. Na releitura via SWD após um toque, o contador de cliques curtos passou de zero para um. |
| Endereços I²C | O firmware identifica os dois módulos. | A leitura de diagnóstico confirmou o INA219 em `0x41` e o OLED em `0x3C`. A busca do INA219 percorre `0x40`–`0x4F`. |
| Sinais I²C | Período nominal de SCL de 20 µs e atividade em SDA. | As capturas individuais mostram atividade em TP1/SCL e TP2/SDA. O espaçamento visual entre pulsos consecutivos de SCL é de aproximadamente 22 µs. |
| INA219 sem carga | Amostra válida com corrente próxima de zero. | O monitor recebeu `INA219_OK`. Uma amostra registrou 816 mV no barramento e −10 µV no shunt, com corrente e potência arredondadas a zero. |
| Motor com fonte em 5 V | A tensão medida acompanha a tensão aplicada, com GND comum. | Após unir os retornos e corrigir o endereço do INA219, quatro amostras via SWD ficaram entre 4,992 e 5,040 V e entre 10 e 40 mA. Em leitura separada, o multímetro em série indicou 17 mA. |
| Indicação de corrente alta | Correntes simuladas abaixo e acima do limiar de teste acionam PA0 e PA1, respectivamente. | As amostras de 100 mA e 500 mA injetadas pelo GDB acionaram as saídas esperadas com limiar de teste de 300 mA. |
| Energia | A integração de 6 W durante 3,6 s resulta em 0,006 Wh. | O teste em software reproduziu 0,006 Wh. |

Fonte: dados do projeto (2026).

[Evidências do GDB e do teste de energia](evidencias/gdb-bancada.txt) · [Captura bruta da etapa inicial de diagnóstico com fonte em 5 V](evidencias/motor-fonte-5v.csv)

### 3.1 Capturas de SDA e SCL

Foram registradas duas capturas individuais com o canal 1 do osciloscópio, com referência no GND comum. Em TP1, a separação entre bordas consecutivas equivale a cerca de 0,44 divisão na escala de 50 µs/div, ou aproximadamente 22 µs por ciclo (45 kHz). Esse valor é uma estimativa pela grade. A Tabela 2 preserva separadamente as leituras automáticas do instrumento, e as Figuras 4 e 5 mostram as formas de onda.

**Tabela 2 — Leituras automáticas do osciloscópio**

| Captura | Arquivo | Medição |
| --- | --- | --- |
| TP1 / SCL | [Imagem original](evidencias/capturas-i2c/tp1-scl.bmp) | CH1, 1 V/div, 50 µs/div, HOLD; leitura automática: 22,2 kHz e 2,828 Vpp. |
| TP2 / SDA | [Imagem original](evidencias/capturas-i2c/tp2-sda.bmp) | CH1, 1 V/div, 200 µs/div, HOLD; leitura automática: 1,4 kHz e 1,320 Vpp. A frequência exibida descreve a atividade de SDA. |

Fonte: dados do projeto (2026).

**Figura 4 — TP1 / SCL: captura individual do canal 1.**

![Captura do osciloscópio em TP1/SCL](evidencias/capturas-i2c/tp1-scl.png)

Fonte: captura de bancada (2026).

**Figura 5 — TP2 / SDA: captura individual do canal 1.**

![Captura do osciloscópio em TP2/SDA](evidencias/capturas-i2c/tp2-sda.png)

Fonte: captura de bancada (2026).

## 4 CONCLUSÃO

O projeto integrou o STM32F411CEU6, o INA219, o OLED e a interface de usuário, com firmware em C e uma placa de circuito impresso de face simples fabricada por transferência de toner. A depuração via SWD confirmou a execução no STM32, a resposta do botão e o reconhecimento dos módulos. As capturas registraram atividade em SCL e SDA, e o ensaio a 5 V produziu leituras de tensão próximas à alimentação aplicada. A seleção dos LEDs foi verificada com amostras injetadas no STM32, e o cálculo de energia foi verificado em software.

## REFERÊNCIAS

MABUCHI MOTOR. **FK-180SH**. [S. l.]: Mabuchi Motor, [2001]. Catálogo técnico. Disponível em: [quartz1.com/price/PIC/240N0014520.pdf#page=55](https://www.quartz1.com/price/PIC/240N0014520.pdf#page=55). Acesso em: 14 dez. 2026.

NXP SEMICONDUCTORS. **I²C-bus specification and user manual**. Rev. 7.0. [S. l.]: NXP, 2021. UM10204. Disponível em: [nxp.com/docs/en/user-guide/UM10204.pdf](https://www.nxp.com/docs/en/user-guide/UM10204.pdf). Acesso em: 14 dez. 2026.

SOLOMON SYSTECH. **SSD1306**: 128 x 64 dot matrix OLED/PLED segment/common driver with controller. Rev. 1.1. [S. l.]: Solomon Systech, 2008. Disponível em: [crystalfontz.com/controllers/uploaded/Solomon_SSD1306_v1.1.pdf](https://www.crystalfontz.com/controllers/uploaded/Solomon_SSD1306_v1.1.pdf). Acesso em: 14 dez. 2026.

STMICROELECTRONICS. **STM32F411xC STM32F411xE**: datasheet. Rev. 8. [S. l.]: STMicroelectronics, 2024. DS10314. Disponível em: [st.com/resource/en/datasheet/dm00115249.pdf](https://www.st.com/resource/en/datasheet/dm00115249.pdf). Acesso em: 14 dez. 2026.

STMICROELECTRONICS. **STM32F411xC/E advanced Arm-based 32-bit MCUs**: reference manual. Rev. 4. [S. l.]: STMicroelectronics, 2025. RM0383. Disponível em: [st.com/resource/en/reference_manual/dm00119316.pdf](https://www.st.com/resource/en/reference_manual/dm00119316.pdf). Acesso em: 14 dez. 2026.

TEXAS INSTRUMENTS. **INA219**: zerø-drift, bidirectional current/power monitor with I²C interface. Rev. G. [S. l.]: Texas Instruments, 2015. SBOS448G. Disponível em: [ti.com/lit/ds/symlink/ina219.pdf](https://www.ti.com/lit/ds/symlink/ina219.pdf). Acesso em: 14 dez. 2026.

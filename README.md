# Monitor de Energia DC

Projeto de sistemas embarcados da UFU para medir tensão, corrente, potência e energia de um motor DC de 12 V. O STM32F411CEU6 lê o INA219, exibe os valores no OLED SSD1306 e sinaliza corrente acima do limite. Um toque curto troca a tela e uma pressão longa zera a energia acumulada.

## Equipe

- **Paulo Antônio Deoterônio Mesquita — 12221EAU012:** hardware, esquemático e PCB.
- **Ítalo Gowbery Mota Vieira — 12311EAU013:** firmware e depuração.
- **Júlio Cézar Benetti Andrade Ortelan — 12311EAU016:** validação e documentação.

## Hardware e firmware

A Black Pill oferece GPIO, I²C e depuração SWD. O INA219 e o OLED compartilham o I²C1. O firmware é escrito em C, com drivers separados da aplicação. A configuração de GPIO e I²C é feita diretamente pelos registradores, sem HAL ou CubeMX. [STM32F411](https://www.st.com/resource/en/datasheet/stm32f411ce.pdf) · [RM0383](https://www.st.com/resource/en/reference_manual/dm00119316.pdf) · [INA219](https://www.ti.com/lit/ds/symlink/ina219.pdf) · [SSD1306](https://www.digikey.com/htmldatasheets/production/2097726/0/0/1/ssd1306.pdf)

```text
Fonte 12 V ── shunt do INA219 ── motor DC ── retorno da fonte
                     │
INA219 e OLED ── I²C1 ── STM32F411 ── SWD ── ST-Link V2
                             │
                        LEDs e botão
```

| Pinos | Ligação |
| --- | --- |
| PB6 / PB7 | SCL / SDA do INA219 e do OLED, com pull-ups a 3,3 V |
| PA0 / PA1 | LEDs verde e vermelho, cada um com resistor de 330 Ω |
| PA2 | Botão ao GND, com pull-up interno |
| PA13 / PA14 | SWDIO / SWCLK do ST-Link V2 |

A lógica usa 3,3 V e terra comum com a fonte de 12 V. Faça os ensaios de GPIO e I²C com o motor e a fonte de 12 V desconectados.

A [lista de ligações e o roteiro do KiCad](hardware/README.md) documentam a montagem para o esquemático e o layout.

## Compilação e gravação

Use o GNU Make, a toolchain `arm-none-eabi`, o OpenOCD e o ST-Link V2.

```bash
make -C firmware monitor
make -C firmware flash-monitor
```

O ELF padrão fica em `firmware/build/monitor-100-320-64/monitor.elf`. A configuração usa o shunt `R100` de 100 mΩ, um OLED de 64 linhas e limiar de alerta padrão de 320 mA. Esse valor corresponde à corrente de rotor bloqueado informada para o motor FK-180SH-09450 a 12 V; o LED vermelho apenas sinaliza a corrente acima do limite e não desliga o motor. Ajuste com `make -C firmware ALERT_MA=<mA>`. Para testes isolados, o Makefile oferece `led-test`, `button-test`, `i2c-scan` e `peripheral-test`.

## Barramento I²C

O I²C1 está configurado para **50 kHz** (`PCLK1=16 MHz`, `CCR=160`), com período de SCL esperado de 20 µs. A busca automática do INA219 percorre `0x40`–`0x4F`; na última bancada o sensor respondeu em `0x41`. O OLED respondeu em `0x3C`. As capturas devem identificar `START`, endereço e bit R/W, `ACK/NACK`, dados e `STOP`. Na leitura do INA219, registre a seleção do registrador e os dois bytes recebidos. Para o OLED, identifique o byte de controle que distingue comando de dados. [Especificação I²C](https://www.nxp.com/docs/en/user-guide/UM10204.pdf)

Verifique os pull-ups dos módulos antes de adicionar resistores. Em cada linha, use a resistência equivalente `R_eq` e estime a subida por `tᵣ ≈ 0,8473 × R_eq × C`. Com 4,7 kΩ, o limite de **300 ns** do OLED corresponde a cerca de 75 pF. Confirme os tempos de subida de SDA e SCL com o osciloscópio e registre o período de SCL, esperado em torno de 20 µs. [Cálculo de pull-ups](https://www.ti.com/lit/pdf/slva689) · [Temporização do SSD1306](https://www.digikey.com/htmldatasheets/production/2097726/0/0/1/ssd1306.pdf#page=54)

## Validação e relatório

| Ensaio | Critério e estado |
| --- | --- |
| SWD, GPIO e GDB | Flash verificada e breakpoint atingido. O GDB confirmou a alternância de PA0/PA1 e a configuração de I²C1. A demonstração ao vivo deve incluir o breakpoint, os registradores e as variáveis da aplicação. |
| Botão | Um toque curto deve trocar de tela uma vez, e uma pressão de cerca de 2 s deve zerar a energia uma vez. A troca de tela foi observada na bancada e o debounce passou em software. Falta registrar a pressão longa com energia acumulada. |
| Barramento real | ACK confirmado nos dois dispositivos. Falta anexar ao relatório capturas de SDA/SCL com quadros, período de SCL e tempos de subida. |
| Integração | O INA219 forneceu leituras sem carga e o OLED exibiu o estado do monitor. A saída GPIO foi conferida com correntes simuladas pelo GDB. Falta demonstrar a mudança de LED com corrente real e comparar as medições com instrumentos de referência. |
| Calibração e energia | Comparar tensão e corrente em três pontos. Metas iniciais: `±(2% + 20 mV)` para tensão, `±(5% + 10 mA)` para corrente e `±10%` para energia em carga estável. O cálculo em software passou para 12 V e 500 mA durante 3,6 s, com resultado de 0,006 Wh. |

A sequência de trabalho é GPIO e SWD, depois captura I²C, integração com carga e revisão final. O relatório deve incluir esquemático, layout e exportações do KiCad, capturas, comparação entre resultado esperado e medido, conclusões e um parágrafo sobre a contribuição de cada integrante.

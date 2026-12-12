# Monitor de Energia DC

## Descrição do projeto

O projeto consiste no desenvolvimento de um sistema embarcado para monitorar o consumo de uma carga DC utilizando o microcontrolador **STM32F411CEU6 (Black Pill)**.

O sistema será capaz de medir tensão, corrente, potência e energia consumida, exibindo os valores em tempo real em um display OLED.

## Alunos

Hardware: Paulo Antônio Deoterônio Mesquita - 12221EAU012

Firmware: Ítalo Gowbery Mota Vieira - 12311EAU013

Validação e documentação: Júlio Cézar Benetti Andrade Ortelan - 12311EAU016

## Componentes principais

- **STM32F411CEU6:** microcontrolador responsável pelo processamento.
- **INA219:** sensor de tensão e corrente com comunicação I2C.
- **OLED SSD1306:** display para exibição das medições.
- **Motor DC 12 V:** carga elétrica monitorada.
- **Fonte DC 12 V:** alimentação do motor.
- **LED verde:** indicação de funcionamento normal.
- **LED vermelho:** alerta de corrente elevada.
- **Botão:** alternância das informações exibidas no display.

## Funcionamento

A carga será alimentada por uma fonte externa de 12 V. A lógica usa alimentação de 3,3 V. O ST-Link fornece essa alimentação somente se o exemplar tiver uma saída de 3,3 V com capacidade verificada para a montagem.

O sensor INA219 medirá a tensão e a corrente consumida pelo motor e enviará os dados ao STM32 por meio do barramento I2C.

O microcontrolador calculará a potência e a energia consumida, apresentando os resultados no display OLED.

O LED verde indicará funcionamento normal, enquanto o vermelho será acionado caso a corrente ultrapasse um limite configurado.

O botão permitirá alternar entre as informações apresentadas no display e zerar a energia acumulada por meio de um pressionamento longo.

## Desenvolvimento

O projeto envolverá:

- Desenvolvimento de esquemático e PCB no Altium.
- Programação do STM32 em C, com configuração direta dos registradores, sem HAL/CubeMX para GPIO e I2C.
- Comunicação I2C com o INA219 e o OLED.
- Implementação dos LEDs e botão utilizando GPIO.
- Depuração utilizando ST-Link V2 e GDB.
- Validação das medições e da comunicação I2C com equipamentos de laboratório.

## Atendimento aos requisitos do projeto

| Requisito | Como será atendido |
|---|---|
| Microcontrolador | Utilização do STM32F411CEU6 (Black Pill). |
| Esquemático elétrico | Desenvolvimento do circuito utilizando o Altium Designer. |
| Layout da PCB | Desenvolvimento de uma placa personalizada para integração dos componentes. |
| GPIO | Controle dos LEDs de sinalização e leitura do botão. |
| Barramento de comunicação | Utilização do I2C para comunicação com o INA219 e o OLED SSD1306. |
| Configuração por registradores | Configuração direta dos periféricos GPIO e I2C, sem utilização de HAL ou CubeMX. |
| Dimensionamento do barramento | Dimensionamento dos resistores de pull-up e definição da frequência de comunicação. |
| Documentação do protocolo | Documentação dos endereços, formato dos quadros, temporização e taxa de comunicação I2C. |
| Integração dos periféricos | Acionamento dos LEDs conforme a corrente medida pelo INA219 e apresentação dos dados no OLED. |
| Firmware modular | Separação dos drivers GPIO, I2C, INA219 e SSD1306 da lógica da aplicação. |
| Depuração | Utilização do ST-Link V2 e GDB para breakpoints, inspeção de registradores e leitura de variáveis. |
| Validação do barramento | Captura dos sinais SDA e SCL utilizando um osciloscópio ou analisador lógico do laboratório. |
| Validação das medições | Comparação dos valores medidos pelo INA219 com instrumentos de referência. |
| Relatório | Documentação do esquemático, layout, testes, resultados e contribuição dos integrantes. |

### Diferenciais previstos

- Fabricação e montagem da PCB utilizando litografia.
- Utilização de timer para leitura periódica do sensor.
- Utilização de interrupção externa (EXTI) para o botão.

## Resultado esperado

Espera-se desenvolver uma placa capaz de monitorar o consumo de uma carga DC em tempo real, exibindo as grandezas elétricas em um display OLED e sinalizando situações de corrente elevada.

O projeto integrará hardware, firmware e comunicação digital em um sistema funcional de monitoramento de energia.

## Proposta para aprovação

**Monitor de energia de um motor DC de 12 V.** Medir a tensão e a corrente do motor com o INA219, calcular potência e energia no STM32F411CEU6 e exibir as grandezas no OLED. Sinalizar corrente elevada por LED e permitir a troca de tela e o reset da energia por botão.

### Diagrama de blocos

```text
Fonte 12 V ── VIN+ [INA219] VIN− ── Motor DC ── retorno da fonte
                       │
                       └── I²C1 ── STM32F411CEU6 ── SWD ── ST-Link ── PC
                             │              │
                          OLED I²C    botão e LEDs
```

A lógica do STM32, do INA219 e do OLED usa 3,3 V e terra comum com o retorno da fonte. PB6 fornece SCL e PB7 fornece SDA. PA0 e PA1 comandam os LEDs verde e vermelho, respectivamente. PA2 lê o botão com pull-up interno. O LED vermelho funciona como alerta. Antes do ensaio com o motor, Paulo identifica o shunt do módulo, confere a capacidade dos condutores e da fonte e dimensiona a proteção contra transientes e a corrente de partida.

O STM32F411CEU6 da Black Pill já está disponível na bancada, tem GPIO suficientes, oferece I²C1 nos pinos escolhidos e permite depuração SWD. O I²C atende ao sensor e ao display com duas linhas compartilhadas. Configuraremos GPIO e I²C diretamente pelos registradores. [Datasheet do STM32F411](https://www.st.com/resource/en/datasheet/stm32f411ce.pdf) · [RM0383](https://www.st.com/resource/en/reference_manual/dm00119316.pdf)

### Componentes e orçamento preliminar

| Quantidade | Item | Estimativa de reposição | Referência técnica |
| --- | --- | ---: | --- |
| 1 | Black Pill STM32F411CEU6 | R$ 70–110 | [Datasheet ST](https://www.st.com/resource/en/datasheet/stm32f411ce.pdf) |
| 1 | Módulo INA219 | R$ 20–35 | [Datasheet TI](https://www.ti.com/lit/ds/symlink/ina219.pdf) |
| 1 | Módulo OLED SSD1306 I²C | R$ 28–37 | [Datasheet Solomon Systech](https://www.digikey.com/htmldatasheets/production/2097726/0/0/1/ssd1306.pdf) |
| 1 de cada | Motor DC e fonte externa de 12 V | R$ 55–105 | A especificação do motor e a corrente nominal da fonte dependem dos exemplares da bancada. |
| 1 conjunto | Dois LEDs, dois resistores de 330 Ω, botão, pull-ups se necessários, conectores e proteção do motor | R$ 15–30 | A proteção e os conectores dependem da corrente de partida medida. |
| 1 de cada | ST-Link V2 e protoboard | Reutilização | [Manual UM1075 do ST-Link V2](https://www.st.com/resource/en/user_manual/dm00026748-st-link-v2-in-circuit-debugger-programmer-for-stm8-and-stm32-stmicroelectronics.pdf) |

Reserva preliminar de **R$ 188–317** para repor os componentes acima, além de eventual frete e fabricação de PCB. Os valores são faixas de planejamento. O grupo deve atualizar o orçamento com a lista final, os modelos da bancada e a cotação da placa, caso opte por fabricar. [Referência de preço do OLED](https://www.proesi.com.br/display-lcd-oled-i2c-0-96-branco-i2c)

### Cronograma proposto após a aprovação

| Semana | Paulo — hardware | Ítalo — firmware | Júlio — validação e documentação |
| --- | --- | --- | --- |
| 1 | Conferir a pinagem, a alimentação e o esquemático da protoboard | Testar SWD, LEDs e botão | Registrar a configuração da bancada e os resultados iniciais |
| 2 | Conferir pull-ups, shunt e conectores no esquemático | Configurar I²C1 e validar INA219 e OLED separadamente | Capturar SDA/SCL e decodificar uma transação de cada dispositivo |
| 3 | Concluir o layout, as verificações de regras e as exportações exigidas pela seção 3.3 | Integrar leitura, exibição, indicação de corrente e cálculo de energia | Medir com instrumentos de referência e comparar com os critérios do plano |
| 4 | Revisar arquivos do Altium e verificar a montagem de potência | Corrigir falhas observadas e preparar a demonstração de GDB | Fechar o relatório, as evidências e a divisão efetiva das contribuições |

## Plano de testes e evidências

O barramento usa I²C em modo padrão, com taxa nominal de 100 kHz. O INA219 deve responder em `0x40` com A0 e A1 em GND, e o OLED em `0x3C` ou `0x3D`, conforme o módulo. Os endereços são de 7 bits. Em cada quadro, identificar START, endereço e bit R/W, ACK/NACK no nono pulso, bytes de dados e STOP. Nas leituras do INA219, identificar também o registrador selecionado e a ordem dos bytes recebidos. Nas escritas do OLED, distinguir o byte de controle dos bytes de comando ou dados. Registrar a taxa e os tempos observados com o instrumento. [Especificação I²C UM10204](https://www.nxp.com/docs/en/user-guide/UM10204.pdf) · [Datasheet INA219](https://www.ti.com/lit/ds/symlink/ina219.pdf) · [Temporização do SSD1306](https://www.digikey.com/htmldatasheets/production/2097726/0/0/1/ssd1306.pdf#page=54)

Para dimensionar cada linha, identificar os pull-ups já presentes nos módulos e calcular sua resistência equivalente em paralelo. Se a linha não tiver pull-up, 4,7 kΩ a 3,3 V é um valor inicial de bancada. A estimativa `tᵣ ≈ 0,8473 × R_eq × C_barramento` dá cerca de 75 pF com 4,7 kΩ para o limite de 300 ns do OLED. Validar com os dois módulos e os cabos reais. Se ajustar o resistor, medir novamente a subida e o nível baixo durante o ACK. Usar o osciloscópio para medir o tempo de subida e o nível baixo, e a decodificação do analisador lógico ou do osciloscópio para registrar os quadros. [Cálculo de pull-up da TI](https://www.ti.com/lit/pdf/slva689) · [Temporização do SSD1306](https://www.digikey.com/htmldatasheets/production/2097726/0/0/1/ssd1306.pdf#page=54)

| Ensaio | Critério de sucesso proposto | Evidência |
| --- | --- | --- |
| SWD e GPIO | Reconhecer o Cortex-M4, verificar a gravação e observar alternância entre PA0 e PA1 a cada 500 ms nominais. | Log do OpenOCD e observação com a montagem identificada. |
| Botão em PA2 | A tensão no pino cai ao pressionar. Cada toque curto troca de tela uma vez. Pressão contínua de cerca de 2 s zera a energia uma vez. | Estado do pino, tempos registrados e observação do OLED. |
| I²C e temporização | Obter ACK nos dois endereços esperados. Confirmar quadros completos, período compatível com 100 kHz, tempos dentro das especificações dos dois módulos e subida de SDA e SCL de até 300 ns com o OLED conectado. | Captura com os endereços decodificados, taxa medida e cursores de tempo de subida. |
| Integração | Com carga de teste limitada e corrente abaixo do limiar, o LED verde acende. Ao ultrapassar o limiar, o LED vermelho acende e a leitura correspondente aparece no OLED. | Corrente de referência, limiar usado, estado dos LEDs e tela antes e depois da transição. |
| Calibração e energia | Comparar tensão e corrente com instrumentos de referência em pelo menos três pontos. Para carga estável, comparar a energia acumulada em cinco minutos com `V_ref × I_ref × 300 / 3600`. Metas iniciais para aprovação: tensão em `±(2% da referência + 20 mV)`, corrente em `±(5% da referência + 10 mA)` e energia em ±10% em um ponto estável em que a parcela fixa da tolerância de corrente seja pequena. | Leituras brutas, instrumentos, shunt, calibração, cálculo e erro medido. |
| Falha de comunicação | Uma transação sem resposta termina por timeout. O firmware indica a falha e suspende a integração durante a lacuna de medição. | Registro do teste e confirmação da recuperação quando o dispositivo voltar a responder. |
| GDB ao vivo | Atingir breakpoint na aplicação integrada, inspecionar GPIO e I²C e ler corrente e limiar. | Saída do GDB com `GPIOA_MODER`, `GPIOA_ODR`, configuração do I²C e variáveis. Evitar a sequência de leitura `SR1` seguida de `SR2` durante uma transação, pois ela pode limpar `ADDR`. |

### Evidências iniciais e relatório

O OpenOCD reconheceu o Cortex-M4 via ST-Link e informou 512 KiB de Flash. O teste dos LEDs foi compilado, gravado e verificado byte a byte. Em quatro paradas no `SysTick_Handler`, `active_led`, `GPIOA_ODR` e `GPIOA_IDR` alternaram entre `0x1` e `0x2`. O campo de modo de PA0/PA1 era `0x5`, com `SysTick` configurado para 500 ms nominais. A observação visual dos LEDs e o tempo real ainda precisam de registro.

O firmware de teste do botão foi gravado e verificado. O GDB confirmou PA2 como entrada (`MODER=0`) com pull-up interno (`PUPDR=1`). Em software, foram testados ruído, toque curto, retenção de 2 s e ausência de eventos repetidos na soltura. O ensaio de toque e retenção na montagem continua pendente.

Na varredura real, o OLED respondeu em `0x3C` e o INA219 em `0x40`. O GDB confirmou `CR2=16`, `CCR=80` e `TRISE=17`. Esses valores configuram a temporização, cuja medição em SDA e SCL fica para o osciloscópio. Durante o teste inicial de dados, SDA ficou baixa com SCL alta e o periférico expirou. Depois de adicionar a recuperação com até nove pulsos em SCL e condição de STOP, o OLED passou a aceitar o padrão de teste e o INA219 forneceu amostras válidas. No monitor integrado sem motor, uma amostra bruta foi de 812 mV no barramento e 0 µV no shunt. Esse ponto sem carga fica fora da calibração.

Para exercitar a integração GPIO e aplicação no alvo, o GDB substituiu o valor bruto do shunt em duas amostras de teste. Com configuração temporária de 100 mΩ e limiar de 300 mA, 100 mA acionou PA0 e 500 mA acionou PA1. Os valores foram injetados para testar a lógica. O ensaio com corrente real e referência externa permanece pendente. Em software, uma carga simulada de 12 V e 500 mA por 3,6 s resultou em 6 W e 0,006 Wh. Foram verificados também o reset da energia, a preservação das frações e o descarte de lacunas de amostragem.

Com o shunt `R100` identificado, o monitor foi regravado com 100 mΩ nominais. No teste sem motor, o GDB registrou 816 mV no barramento, −10 µV no shunt, corrente e potência arredondadas a zero, leitura válida e OLED inicializado. O usuário confirmou a exibição da mensagem `CONFIGURE SHUNT` antes da troca de perfil. O próximo registro visual deve mostrar V, I e P com o novo perfil.

### Builds de bancada

| Comando | Comportamento |
| --- | --- |
| `make -C firmware led-test` | Alterna PA0 e PA1 a cada 500 ms nominais. |
| `make -C firmware button-test` | Um toque alterna o LED ativo. Uma pressão longa volta para o verde. As variáveis `short_presses` e `long_presses` registram os eventos para o GDB. |
| `make -C firmware i2c-scan` | Consulta os endereços de 7 bits de `0x08` a `0x77` com I²C1 em PB6/PB7. O verde indica ACK do INA219 e do OLED esperado. |
| `make -C firmware peripheral-test` | Envia um quadriculado ao OLED de 64 linhas em `0x3C` e lê os valores brutos do INA219, inspecionáveis em `last_sample`. |
| `make -C firmware monitor` | Lê o INA219, calcula corrente, potência e energia com o shunt R100, atualiza o OLED e processa o botão. O limiar habilita a sinalização de corrente elevada. |

Cada build gera `.elf`, `.bin` e `.map` em `firmware/build/`. Para gravar diretamente com OpenOCD, use o nome do perfil com o prefixo `flash-`. Se o OpenOCD já estiver servindo na porta 3333, use essa sessão pelo GDB ou encerre-a antes de abrir outra.

No scanner, `RCC_AHB1ENR` habilita GPIOB e `RCC_APB1ENR` habilita I²C1. `GPIOB_AFRL` seleciona AF4 e `GPIOB_OTYPER` configura as linhas como open-drain. Com APB1 a 16 MHz após reset, `I2C_CR2.FREQ=16`, `CCR=80` e `TRISE=17` configuram o modo padrão de 100 kHz nominais. Inspecione `scan_result` depois que `scans_completed` for maior que zero. Os valores são `0` (ACK), `1` (NACK), `2` (timeout) e `3` (erro). [RM0383, configuração do I²C](https://www.st.com/resource/en/reference_manual/rm0383-stm32f411xce-advanced-armbased-32bit-mcus-stmicroelectronics.pdf#page=476)

Os parâmetros do monitor são `SHUNT_MOHM` (resistência em mΩ), `ALERT_MA` (limiar em mA) e `OLED_ROWS` (32 ou 64). Os padrões são `100`, `0` e `64`, respectivamente. O valor nominal de 100 mΩ vem da marcação `R100` confirmada no módulo da bancada. A opção `SHUNT_MOHM=0` exibe a tensão do barramento e o valor bruto do shunt, útil para caracterizar outro módulo. O alerta por corrente fica inativo até definir um limiar de bancada. Compare as leituras com um instrumento de referência para calibrar o módulo. Para ler o INA219, o driver emite STOP após selecionar o registrador e gera um novo START para a leitura de dois bytes. [Marcação de resistores SMD](https://www.vishay.com/docs/20020/smdmark.pdf) · [Errata ES0287 do STM32F411](https://www.st.com/resource/en/errata_sheet/es0287-stm32f411xcxe-device-errata-stmicroelectronics.pdf)

O relatório final reunirá a revisão do esquemático e do layout, as exportações pedidas na seção 3.3, os arquivos de captura, uma tabela de valores esperados e medidos com seus erros, as conclusões e um parágrafo sobre a contribuição efetiva de cada integrante. Na defesa, cada pessoa deve conseguir explicar suas entregas e o grupo deve demonstrar a integração e o GDB.

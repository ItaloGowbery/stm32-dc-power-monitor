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

A carga usa uma fonte externa de 12 Vcc. O STM32 é alimentado por USB.

O sensor INA219 medirá a tensão e a corrente consumida pelo motor e enviará os dados ao STM32 por meio do barramento I2C.

O microcontrolador calculará a potência e a energia consumida, apresentando os resultados no display OLED.

O LED verde indicará funcionamento normal, enquanto o vermelho será acionado caso a corrente ultrapasse um limite configurado.

O botão permitirá alternar entre as informações apresentadas no display e zerar a energia acumulada por meio de um pressionamento longo.

## Hardware no Altium Designer

A variante atual usa uma única camada de cobre na face inferior, com o esquemático e os componentes da Rev05N. O arquivo editável já está configurado para receber o novo posicionamento e roteamento. [Projeto de uma camada](hardware/eFuse_STM32_Uma_Camada.PrjPcb) · [Lista completa de materiais](hardware/docs/BOM_Engenharia_Uma_Camada.md) · [Estado e próximos passos](hardware/docs/PCB_Uma_Camada.md)

O projeto editável Rev05M inclui o esquemático, a PCB de duas camadas e as bibliotecas do monitor com proteção TPS259474L. A placa mede 100 × 80 mm e tem espessura nominal de 1,6 mm no CAD. A revisão corrige os contatos de MENU e REARME para o botão Alps selecionado. O Altium registrou zero violações nas regras de PCB executadas. O divisor de entrada foi dimensionado para a faixa de 10,8 a 13,2 V. A liberação depende da montagem e proteção da entrada, das conferências físicas e dos ensaios. [Projeto, pinagem e estado da validação](hardware/README.md)

A Rev05N incorpora proteção contra polaridade invertida e um fusível compacto ao esquemático e à PCB. O Altium registrou zero violações nas regras executadas após reabrir a placa. A revisão é destinada à conferência de engenharia. A montagem do borne de saída J2, os arquivos de fabricação da Rev05N e os ensaios físicos seguem pendentes. [Projeto Rev05N](hardware/eFuse_STM32_Rev05N.PrjPcb) · [Detalhes da entrada](hardware/docs/Protecao_de_Entrada_Rev05N.md)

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
- Cálculo da energia acumulada ao longo do tempo.
- Monitoramento simultâneo de dois dispositivos no barramento I2C.

## Resultado esperado

Espera-se desenvolver uma placa capaz de monitorar o consumo de uma carga DC em tempo real, exibindo as grandezas elétricas em um display OLED e sinalizando situações de corrente elevada.

O projeto integrará hardware, firmware e comunicação digital em um sistema funcional de monitoramento de energia.

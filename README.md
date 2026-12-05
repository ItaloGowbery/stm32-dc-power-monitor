# Monitor de Energia DC com eFuse STM32

Monitor acadêmico de tensão, corrente, potência e energia de um motor de 12 Vcc. O INA219 mede a carga, a Black Pill com STM32F411CEU6 processa os dados e o OLED SSD1306 apresenta as leituras. O LED verde indica operação normal. O LED vermelho sinaliza falha. O botão MENU alterna as telas e o botão REARME libera uma falha após a verificação da causa.

## Projeto ativo

Abra o arquivo de projeto no Altium Designer e mantenha a estrutura da pasta de hardware. A PCB tem uma única camada de cobre na face inferior e está em desenvolvimento. [Projeto editável](hardware/eFuse_STM32_Uma_Camada.PrjPcb) · [Estado e montagem](hardware/README.md) · [Lista de materiais](hardware/docs/BOM_Engenharia_Uma_Camada.md)

**Fabricação em revisão.** A comparação com a Black Pill WeAct V3 confirmou que o footprint de U1 tem as fileiras espelhadas para montagem superior. Aguarde a correção do footprint e a nova revisão do roteamento antes de fabricar ou energizar uma placa desta revisão. [Orientação de U1](hardware/docs/PCB_Uma_Camada.md#orientacao-da-black-pill)

## Integração do firmware

O firmware previsto usa C com configuração direta dos registradores de GPIO e I²C, sem HAL ou CubeMX para esses periféricos. Os blocos necessários incluem drivers GPIO, I²C, INA219 e SSD1306, leitura periódica por timer, tratamento de botão e lógica de monitoramento e proteção. A depuração usa ST-Link V2 e GDB. A sequência de estados e a ordem dos conectores estão documentadas para integração. [Pinagem e estados](hardware/docs/Pinagem_e_Estados.md)

## Alunos

Hardware: Paulo Antônio Deoterônio Mesquita - 12221EAU012

Firmware: Ítalo Gowbery Mota Vieira - 12311EAU013

Validação e documentação: Júlio Cézar Benetti Andrade Ortelan - 12311EAU016

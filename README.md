# Monitor de Energia DC com eFuse STM32

Monitor acadêmico de tensão, corrente, potência e energia de um motor de 12 Vcc. O INA219 mede a carga, a Black Pill com STM32F411CEU6 processa os dados e o OLED SSD1306 apresenta as leituras. O LED verde indica operação normal. O LED vermelho sinaliza falha. O botão MENU alterna as telas e o botão REARME libera uma falha após a verificação da causa.

## Projeto ativo

Abra o arquivo de projeto no Altium Designer e mantenha a estrutura da pasta de hardware. A PCB tem uma única camada de cobre na face inferior e está em desenvolvimento. [Projeto editável](hardware/eFuse_STM32_Uma_Camada.PrjPcb) · [Estado e montagem](hardware/README.md) · [Lista de materiais](hardware/docs/BOM_Engenharia_Uma_Camada.md)

**Revisão da Black Pill concluída no CAD.** O footprint foi corrigido e as 40 redes estão conectadas. Use a saída CAM desta revisão para conversar com o laboratório e confira o encaixe e a pinagem dos módulos físicos antes de montar. [Orientação de U1 e estado do roteamento](hardware/docs/PCB_Uma_Camada.md#orientação-da-black-pill)

## Integração do firmware

O firmware M1 usa C com acesso direto aos registradores. Ele mantém a carga desligada desde o reset e informa versão e causa do reset pela UART. O binário foi conferido em um emulador Cortex-M. A gravação por SWD e a confirmação do nível de PA8 na placa física aguardam a bancada. A próxima integração abrange I²C, INA219, ADC e OLED. [Compilar e testar o firmware](firmware/README.md) · [Pinagem e estados](hardware/docs/Pinagem_e_Estados.md)

## Alunos

Hardware: Paulo Antônio Deoterônio Mesquita - 12221EAU012

Firmware: Ítalo Gowbery Mota Vieira - 12311EAU013

Validação e documentação: Júlio Cézar Benetti Andrade Ortelan - 12311EAU016

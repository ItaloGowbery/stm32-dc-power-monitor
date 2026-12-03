# ERC e redes da Rev05H

O Altium Designer Professional 26.10.1 registrou **0 erros fatais, 0 erros e 12 avisos** ao compilar o projeto após reabrir os arquivos revisados. Antes da correção havia 15 avisos. As configurações do ERC foram mantidas na comparação.

Os pinos DVDT (7), ILM (9) e ITIMER (10) do TPS259474L agora têm o tipo elétrico **Output** no esquemático e na biblioteca. A TI classifica os três como saídas analógicas. Essa correção retirou os avisos de `DVDT_NODE`, `ILM_NODE` e `ITIMER_NODE`. [Datasheet TPS25947, tabela 5-1](https://www.ti.com/lit/ds/symlink/tps25947.pdf#page=5)

## Revisão dos avisos

| Rede | Fonte ou polarização conferida no esquema |
| --- | --- |
| BTN_MENU | Pull-up RBTN1 para 3V3 e SW1 para GND. |
| BTN_REARM | Pull-up RBTN2 para 3V3 e SW2 para GND. |
| CURRENT_SEL | Pull-up RSEL para 3V3 e jumper SW3 para GND. |
| EN_UVLO | Derivação R1/R2 do divisor de entrada. O transistor Q1 pode levar o nó a GND. |
| NRST | Linha de reset do módulo, acessível pelo depurador em J6. |
| OVLO_NODE | Derivação R2/R3 do divisor de entrada. |
| PGTH_NODE | Divisor R4/R5 alimentado por VOUT_EFUSE. |
| SWCLK | Clock fornecido pelo depurador conectado a J6. |
| UART_RX | Entrada para o transmissor externo conectado a J5. |
| VIN_FUSED | Fonte externa de 12 V em J1, pela passagem do fusível F1. |
| VOUT | Saída protegida U2-6 (VOUT_EFUSE), após o shunt RSH1. |
| VOUT_ADC | Divisor RADC1/RADC2 a partir de VOUT, seguido por RADC3. |

Os avisos continuam visíveis no ERC. A verificação em bancada cobre as tensões, estados lógicos e comportamento durante a partida. [Procedimento de bancada](../docs/Procedimento_de_Bancada_Rev04.md)

## Correspondência entre esquemático e PCB

Foram comparados os pinos do esquemático compilado com os pads da PCB, por designador, pad físico e rede atribuída. Foi aplicado o mapa de pinos salvo no modelo ativo de cada símbolo. A Black Pill é o único componente em que a numeração lógica e a física diferem.

| Verificação | Resultado |
| --- | ---: |
| Componentes coincidentes por designador | 73 |
| Redes atribuídas coincidentes | 37 |
| Terminais lógicos conectados coincidentes | 189 |
| Pads físicos de componentes com rede atribuída | 193 |
| Divergências nas redes atribuídas | 0 |

SW1 e SW2 têm dois pads físicos para cada terminal, o que explica os quatro pads adicionais. A PCB tem 24 pads de U1 sem rede. Entre eles, o pad físico 1 corresponde ao PB12, que o compilador lista como `NetU1_20` sem outro terminal.

A PCB e as respectivas saídas CAM continuam na Rev05H. Esta revisão do símbolo preservou as redes compiladas do esquemático e o conteúdo da PCB. A comparação valida as atribuições digitais de rede. A montagem e o funcionamento continuam sujeitos às verificações físicas. [DRC e saídas CAM](README.md)

## Identificação dos arquivos verificados

| Arquivo | SHA-256 |
| --- | --- |
| [Esquemático](../schematic/eFuse_STM32_Rev04.SchDoc) | `f0900242513f6b2c9db55edbf3b9d2b37f3894c03e29482e1f2a472ca8a7ad92` |
| [Biblioteca de símbolos](../libraries/eFuse_STM32_Standard.SchLib) | `a23addee301029a9e316e747a8a1af3b1090b54741c35587134fdae2b5335240` |
| [PCB](../pcb/eFuse_STM32_Rev05H.PcbDoc) | `a9700a0cb15843edb3f7f588cbc144d93c678cefee90f75efac0e91337f791ac` |

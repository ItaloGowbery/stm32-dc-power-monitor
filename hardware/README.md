# Hardware do monitor de energia DC

O projeto Altium usa o STM32F411CEU6 no módulo Black Pill, o INA219B com resistor de medição de 50 mΩ, o OLED SSD1306 e o fusível eletrônico TPS259474L. A carga é um motor de 12 Vcc. A lógica é alimentada por USB. A variante atual usa uma única camada de cobre na face inferior e está pronta para o trabalho de posicionamento e roteamento. [Projeto editável de uma camada](eFuse_STM32_Uma_Camada.PrjPcb) · [Estado e sequência de trabalho](docs/PCB_Uma_Camada.md) · [Lista de materiais](docs/BOM_Engenharia_Uma_Camada.md)

## Revisões disponíveis

| Revisão | Projeto editável | Estado |
| --- | --- | --- |
| Uma camada | [eFuse_STM32_Uma_Camada.PrjPcb](eFuse_STM32_Uma_Camada.PrjPcb) | Base editável com cobre inferior, componentes e redes da Rev05N. Posicionamento definitivo e roteamento pendentes |
| Rev05N | [eFuse_STM32_Rev05N.PrjPcb](eFuse_STM32_Rev05N.PrjPcb) | Referência de duas camadas com a proteção de entrada integrada. Redes conferidas e DRC sem violações nas regras executadas. Montagem e CAM pendentes |
| Rev05M | [eFuse_STM32.PrjPcb](eFuse_STM32.PrjPcb) | Revisão de referência com Gerbers. Corrige os contatos de SW1/SW2 e passa no DRC nativo após reabrir |
| Rev05J | [eFuse_STM32_Rev05J.PrjPcb](eFuse_STM32_Rev05J.PrjPcb) | Divisor UVLO/OVLO corrigido. Referência anterior à correção de SW1/SW2 |
| Rev05H | [eFuse_STM32_Rev05H.PrjPcb](eFuse_STM32_Rev05H.PrjPcb) | Referência anterior à alteração dos valores do divisor |
| Rev04X | [eFuse_STM32_Rev04X.PrjPcb](eFuse_STM32_Rev04X.PrjPcb) | Serigrafia revisada e DRC elétrico sem violações |
| Rev04W | [eFuse_STM32_Rev04W.PrjPcb](eFuse_STM32_Rev04W.PrjPcb) | DRC com zero curtos, conexões pendentes e folgas elétricas |
| Rev04V | [eFuse_STM32_Rev04V.PrjPcb](eFuse_STM32_Rev04V.PrjPcb) | Corrige as folgas nos escapes de U1. O DRC registra quatro folgas em U2 |
| Rev04U | [eFuse_STM32_Rev04U.PrjPcb](eFuse_STM32_Rev04U.PrjPcb) | Referência com DRC do Altium após recálculo dos dois planos GND |

Abra o arquivo PrjPcb da revisão escolhida no Altium Designer. O projeto de uma camada reúne a [PCB de cobre inferior](pcb/eFuse_STM32_Uma_Camada.PcbDoc), o [esquemático Rev05N](schematic/eFuse_STM32_Rev05N.SchDoc) e as [bibliotecas do projeto](libraries/). O footprint de U2 está incorporado nas PCBs. Para inserir ou atualizar esse footprint pelo esquemático, siga a [importação da biblioteca oficial da TI](libraries/README.md).

## Arquivos de engenharia

- [Estado das revisões de duas camadas e resultados do DRC](docs/Estado_Atual.md)
- [Proteção contra polaridade invertida, fusível compacto e ensaios da Rev05N](docs/Protecao_de_Entrada_Rev05N.md)
- [Requisitos e cálculos](docs/Auditoria_Requisitos_e_Calculos_Rev04.md)
- [BOM de engenharia e correspondência de footprints](docs/BOM_Engenharia_Rev05M.md)
- [Pinagem e estados do hardware para integração do firmware](docs/Mapa_de_Pinos_e_Estados_Rev04.md)
- [Footprints e interfaces mecânicas](docs/Matriz_de_Footprints_Rev04.md)
- [Ficha de medições dos componentes e do motor](docs/Ficha_de_Medicoes_Pendentes_Rev04.md)
- [Procedimento de bancada](docs/Procedimento_de_Bancada_Rev04.md)
- [Relatórios do DRC e evidências de validação](validation/README.md)
- [ERC e conferência de redes entre esquemático e PCB](validation/ERC_e_Redes_Rev05H.md)
- [Gerbers e furação da Rev05M para conferência](validation/cam/Rev05M/)

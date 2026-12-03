# Hardware do monitor de energia DC

O projeto Altium usa o STM32F411CEU6 no módulo Black Pill, o INA219B com shunt Kelvin de 50 mΩ, o OLED SSD1306 e o eFuse TPS259474L no caminho de potência. A carga é um motor de 12 Vcc. A lógica é alimentada por USB. A PCB de duas camadas mede 100 × 80 mm com espessura nominal de 1,6 mm no CAD.

## Revisões disponíveis

| Revisão | Projeto editável | Estado |
| --- | --- | --- |
| Rev05H | [eFuse_STM32.PrjPcb](eFuse_STM32.PrjPcb) | Revisão atual. Zero violações nas regras executadas pelo DRC nativo, inclusive após reabrir a PCB |
| Rev04X | [eFuse_STM32_Rev04X.PrjPcb](eFuse_STM32_Rev04X.PrjPcb) | Serigrafia revisada e DRC elétrico sem violações |
| Rev04W | [eFuse_STM32_Rev04W.PrjPcb](eFuse_STM32_Rev04W.PrjPcb) | DRC com zero curtos, conexões pendentes e folgas elétricas |
| Rev04V | [eFuse_STM32_Rev04V.PrjPcb](eFuse_STM32_Rev04V.PrjPcb) | Corrige as folgas nos escapes de U1. O DRC registra quatro folgas em U2 |
| Rev04U | [eFuse_STM32_Rev04U.PrjPcb](eFuse_STM32_Rev04U.PrjPcb) | Referência com DRC do Altium após recálculo dos dois planos GND |

Abra o arquivo PrjPcb da revisão escolhida no Altium Designer. As revisões compartilham o [esquemático](schematic/eFuse_STM32_Rev04.SchDoc) e as [bibliotecas do projeto](libraries/). O footprint de U2 está incorporado nas PCBs. Para inserir ou atualizar esse footprint pelo esquemático, siga a [importação da biblioteca oficial da TI](libraries/README.md).

## Arquivos de engenharia

- [Estado atual, resultados do DRC e pendências de fabricação](docs/Estado_Atual.md)
- [Requisitos e cálculos](docs/Auditoria_Requisitos_e_Calculos_Rev04.md)
- [BOM de engenharia e correspondência de footprints](docs/BOM_Engenharia_Rev04W.md)
- [Pinagem e estados do hardware para integração do firmware](docs/Mapa_de_Pinos_e_Estados_Rev04.md)
- [Footprints e interfaces mecânicas](docs/Matriz_de_Footprints_Rev04.md)
- [Ficha de medições dos componentes e do motor](docs/Ficha_de_Medicoes_Pendentes_Rev04.md)
- [Procedimento de bancada](docs/Procedimento_de_Bancada_Rev04.md)
- [Relatórios do DRC e evidências de validação](validation/README.md)
- [ERC e conferência de redes entre esquemático e PCB](validation/ERC_e_Redes_Rev05H.md)
- [Gerbers e furação da Rev05H para conferência](validation/cam/Rev05H/)

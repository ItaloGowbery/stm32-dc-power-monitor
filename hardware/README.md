# Hardware eFuse STM32

Trabalhe pelo arquivo de projeto abaixo. O esquemático e as bibliotecas vinculadas ficam nas pastas do projeto. O nome Rev05N em um esquemático ou biblioteca identifica a revisão de origem desses arquivos. A PCB ativa tem cobre apenas na face inferior. [Abrir projeto Altium](eFuse_STM32_Uma_Camada.PrjPcb)

| Arquivo | Função |
| --- | --- |
| Projeto .PrjPcb | Abre a revisão ativa e carrega os documentos vinculados |
| Esquemático .SchDoc | Define os componentes, valores e conexões |
| Placa .PcbDoc | Contém o posicionamento, a geometria e o roteamento |
| Bibliotecas .SchLib e .PcbLib | Contêm símbolos e desenhos físicos dos componentes |
| Documentação técnica | Reúne a lista de materiais, a pinagem, o estado da PCB e os ensaios |

- [PCB de uma camada e condições de fabricação](docs/PCB_Uma_Camada.md)
- [Lista completa de materiais](docs/BOM_Engenharia_Uma_Camada.md)
- [Pinagem e estados de operação](docs/Pinagem_e_Estados.md)
- [Conferências físicas e ensaios de bancada](docs/Validacao_de_Bancada.md)

## Footprint de U2

O footprint RPW0010A-MFG de U2 está incorporado na PCB. Para inserir uma nova instância ou atualizar esse modelo pelo esquemático, extraia o desenho do projeto de referência da TI. Abra o PcbDoc do TIDA-010231, use **Design → Make PCB Library** e copie somente RPW0010A-MFG para uma biblioteca local chamada TI_RPW0010A_Official.PcbLib. Instale a biblioteca em **Available Libraries**, preserve a associação dos pinos 1 a 10 e confira cobre, máscara, pasta e orientação antes de aplicar alterações à placa. [Arquivos CAD da TI](https://www.ti.com/tool/TIDA-010231) · [Datasheet do TPS25947](https://www.ti.com/lit/ds/symlink/tps25947.pdf)

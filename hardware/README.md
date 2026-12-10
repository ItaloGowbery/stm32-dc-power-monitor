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
- [Pacote CAM da revisão 4768b8b para conferência com o laboratório](https://github.com/ItaloGowbery/stm32-dc-power-monitor/releases/tag/pcb-4768b8b-revisao-cam)
- [Lista completa de materiais](docs/BOM_Engenharia_Uma_Camada.md)
- [Pinagem e estados de operação](docs/Pinagem_e_Estados.md)
- [Limites calculados da proteção](docs/Limites_da_Protecao.md)
- [Conferências físicas e ensaios de bancada](docs/Validacao_de_Bancada.md)

## Footprint de U2

A biblioteca de projeto `eFuse_STM32_U2.PcbLib` inclui o desenho de solda `RPW0010A-MFG` para o TPS259474LRPWR. O modelo 2D veio do componente já colocado na placa e mantém os dez terminais, as regiões de cobre, máscara e pasta e a marcação de montagem. O modelo 3D fica na instância que já está na placa. Abra o `.PrjPcb` com a estrutura de pastas preservada para acessar a biblioteca. [Biblioteca de U2](libraries/eFuse_STM32_U2.PcbLib) · [Desenho do encapsulamento RPW0010A](https://www.ti.com/lit/ds/symlink/tps25947.pdf#page=72)

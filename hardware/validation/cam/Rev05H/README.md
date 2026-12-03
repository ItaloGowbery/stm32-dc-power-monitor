# Conferência CAM da Rev05H

Arquivos exportados pelo Altium Designer Professional 26.10.1. A revisão está disponível para conferência de engenharia. A liberação de fabricação depende das verificações físicas e de processo. [Estado do hardware](../../../docs/Estado_Atual.md)

| Arquivo | Conteúdo |
| --- | --- |
| [GTL](eFuse_STM32_Rev05H.GTL) e [GBL](eFuse_STM32_Rev05H.GBL) | Cobre superior e inferior |
| [GTS](eFuse_STM32_Rev05H.GTS) e [GBS](eFuse_STM32_Rev05H.GBS) | Aberturas da máscara superior e inferior |
| [GTO](eFuse_STM32_Rev05H.GTO) | Serigrafia superior |
| [GTP](eFuse_STM32_Rev05H.GTP) | Pasta de solda superior |
| [GM1](eFuse_STM32_Rev05H.GM1) | Contorno nominal da PCB |
| [Plated.TXT](eFuse_STM32_Rev05H-Plated.TXT) | Furação metalizada Excellon |
| [BoardEdgeRout.TXT](eFuse_STM32_Rev05H-BoardEdgeRout.TXT) | Percurso de fresagem externa com ferramenta nominal de 2 mm |
| [DRR](eFuse_STM32_Rev05H.DRR) | Relatório de furação do Altium |

## Conferências

- Os arquivos foram lidos com Gerbonara 1.6.3. Os Gerbers de cobre, máscara, serigrafia, pasta e contorno compartilham as coordenadas absolutas. O Gerber e o Excellon usam polegadas no formato 2:5.
- A linha central do contorno GM1 é um retângulo fechado de 100 × 80 mm. O percurso de fresagem foi exportado com a compensação externa da ferramenta.
- O Excellon contém 243 furos metalizados. Entre eles estão 151 vias de Ø0,305 mm e quatro furos de montagem de Ø3,2 mm. Os centros dos quatro furos ficam em (5, 5), (95, 5), (5, 75) e (95, 75) mm em relação ao canto inferior esquerdo da placa. Nesta revisão, todos os furos exportados são PTH.
- A comparação geométrica calculada entre furação e Gerbers de máscara confirmou que as aberturas de máscara ficam fora dos 151 furos de via em ambas as faces.

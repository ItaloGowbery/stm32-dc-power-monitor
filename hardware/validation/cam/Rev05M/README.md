# Conferência CAM da Rev05M

Arquivos exportados pelo Altium Designer Professional 26.10.1 para revisão de engenharia. A fabricação depende da revisão da montagem e proteção da entrada e das verificações físicas. [Estado do hardware](../../../docs/Estado_Atual.md)

| Arquivo | Conteúdo |
| --- | --- |
| [GTL](eFuse_STM32_Rev05M.GTL) e [GBL](eFuse_STM32_Rev05M.GBL) | Cobre superior e inferior |
| [GTS](eFuse_STM32_Rev05M.GTS) e [GBS](eFuse_STM32_Rev05M.GBS) | Aberturas de máscara superior e inferior |
| [GTO](eFuse_STM32_Rev05M.GTO) | Serigrafia superior |
| [GTP](eFuse_STM32_Rev05M.GTP) | Pasta de solda superior |
| [GM1](eFuse_STM32_Rev05M.GM1) | Contorno nominal da PCB |
| [Plated.TXT](eFuse_STM32_Rev05M-Plated.TXT) | Furação metalizada Excellon |
| [BoardEdgeRout.TXT](eFuse_STM32_Rev05M-BoardEdgeRout.TXT) | Percurso externo da fresa de 2 mm |
| [DRR](eFuse_STM32_Rev05M.DRR) | Relatório de furação do Altium |

A leitura no Gerbonara 1.6.3 confirmou **244 furos metalizados**, incluindo **152 vias de Ø0,305 mm**. A diferença em relação à Rev05J é uma via adicional da rede BTN_MENU. Os oito furos dos dois botões ficam nas mesmas posições e continuam com Ø1,0 mm. As aberturas de máscara ficam fora da furação das vias nas duas faces. O percurso de fresagem é idêntico ao da Rev05J, com contorno nominal de 100 × 80 mm. [Conferência anterior](../Rev05J/)

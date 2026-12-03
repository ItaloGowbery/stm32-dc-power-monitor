# Estado do hardware em 03/12/2026

## Rev04X · candidata atual

A preparação da serigrafia no Altium recortou contornos e reposicionou referências. O DRC nativo registrou **zero conexões pendentes, curtos, violações de folga elétrica e largura**. Permaneceram 54 ocorrências de máscara e 35 de serigrafia, das quais 29 envolvem máscara e 6 envolvem outros elementos da própria serigrafia. [Conferência Rev04X](../validation/Conferencia_Arquivo_Rev04X.txt)

A BOM foi conferida contra os 73 designadores e footprints reais do projeto Rev04W. O esquema é comum às duas revisões. [BOM de engenharia](BOM_Engenharia_Rev04W.md)

## Rev04W

O Altium recalculou os dois polígonos GND, salvou a PCB e executou o DRC. Foram registradas **zero conexões pendentes, zero curtos e zero violações de folga elétrica, largura de trilha, tamanho de furo e espaçamento entre furos**. A revisão mantém 10 mil para a regra geral de folga entre redes. [DRC nativo](../validation/DRC_Rev04W.html)

Os escapes de OVLO, PG, GND e ILM junto a U2 receberam cinco segmentos de 0,127 mm (5 mil). A regra de largura local usa as quatro redes e duas áreas restritas da camada superior. As folgas entre trilhas, pads e regiões de cobre foram verificadas pelo DRC. A largura local precisa ser confirmada com o processo de fabricação escolhido. [Consulta espacial no Altium](https://www.altium.com/documentation/altium-designer/pcb/query-functions/membership-checks)

| Categoria | Rev04U | Rev04V | Rev04W |
| --- | ---: | ---: | ---: |
| Conexões pendentes | 0 | 0 | 0 |
| Curtos | 0 | 0 | 0 |
| Folga elétrica | 11 | 4 | 0 |
| Faixa de máscara entre aberturas | 55 | 54 | 54 |
| Serigrafia para máscara | 434 | 434 | 434 |
| Serigrafia para serigrafia | 154 | 154 | 154 |
| Total | 654 | 646 | 642 |

## Rev04U

A transferência do esquemático para a PCB confirmou C3 entre VOUT_EFUSE e GND, antes do shunt. O capacitor selecionado é TDK C2012X7R1H475K125AE, 4,7 µF ±10%, X7R, 50 V e 0805. O ramo de saída mede 2,19 mm desde a derivação existente. O retorno dedicado até a via de GND de U2 mede 11,89 mm, com conexões em paralelo pelos polígonos. A efetividade do desacoplamento e os transitórios do motor dependem de verificação em bancada. [Datasheet do TPS25947](https://www.ti.com/lit/ds/symlink/tps25947.pdf) · [Curvas do capacitor TDK](https://product.tdk.com/en/system/files/dam/doc/product/capacitor/ceramic/mlcc/charasheet/c2012x7r1h475k125ae.pdf)

O DRC foi executado no Altium Designer 26.10.1 após o recálculo dos dois polígonos GND. Havia 37 redes no arquivo.

| Categoria | Ocorrências |
| --- | ---: |
| Conexões pendentes | 0 |
| Curtos | 0 |
| Folga elétrica | 11 |
| Faixa de máscara entre aberturas | 55 |
| Serigrafia para máscara | 434 |
| Serigrafia para serigrafia | 154 |
| Total | 654 |

A Rev04U tem 7 ocorrências de folga nos escapes de U1 e 4 nos de U2. Confira as coordenadas e medidas em [Conferência da Rev04U](../validation/Conferencia_Arquivo_Rev04U.txt).

## Rev04V

A PCB troca 27 segmentos por 34 e reposiciona uma via de I²C, mantendo as regras elétricas da revisão anterior. O DRC nativo confirmou a correção das sete ocorrências nos escapes de U1. As quatro folgas restantes envolvem trilhas e regiões do footprint de U2. [Conferência Rev04V](../validation/Conferencia_Arquivo_Rev04V.txt)

## Itens de fechamento

1. Concluir a revisão dos 54 casos de máscara e dos 35 conflitos de serigrafia registrados na Rev04X.
2. Medir a revisão física, a pinagem e o envelope dos módulos e conectores. Conferir a furação e a montagem. [Ficha de medições](Ficha_de_Medicoes_Pendentes_Rev04.md)
3. Consolidar as regras com o processo de fabricação que a equipe vai usar. O layout atual é de duas camadas. A litografia proposta no projeto requer confirmação de como serão produzidos o cobre dos dois lados e as vias.
4. Caracterizar a corrente em regime e o pico e a duração da partida do motor de 12 V. Validar o estado seguro, o rearme, a proteção e os transitórios na saída. [Procedimento de bancada](Procedimento_de_Bancada_Rev04.md)
5. Gerar Gerbers e NC Drill após a revisão mecânica e a aprovação de fabricação. A Rev04X segue como candidata de engenharia.

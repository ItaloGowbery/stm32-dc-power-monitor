# Estado do hardware em 03/12/2026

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

A PCB de trabalho troca 27 segmentos por 34 e reposiciona uma via de I²C, mantendo as regras elétricas da revisão anterior. O plano de correção busca resolver as 11 ocorrências registradas na Rev04U. No Altium, execute **Tools → Polygon Pours → Repour All**, salve e repita o DRC para confirmar as folgas, a conectividade e os curtos. Os trajetos planejados estão documentados por componente. [U1](../validation/Plano_Ajustes_U1_Rev04V.txt) · [U2](../validation/Plano_Ajustes_U2_Rev04V.txt)

## Itens de fechamento

1. Confirmar no Altium o resultado das folgas na Rev04V e revisar máscara e serigrafia.
2. Medir a revisão física, a pinagem e o envelope dos módulos e conectores. Conferir a furação e a montagem. [Ficha de medições](Ficha_de_Medicoes_Pendentes_Rev04.md)
3. Consolidar as regras com o processo de fabricação que a equipe vai usar. O layout atual é de duas camadas. A litografia proposta no projeto requer confirmação de como serão produzidos o cobre dos dois lados e as vias.
4. Caracterizar a corrente em regime e o pico e a duração da partida do motor de 12 V. Validar o estado seguro, o rearme, a proteção e os transitórios na saída. [Procedimento de bancada](Procedimento_de_Bancada_Rev04.md)
5. Gerar Gerbers e NC Drill após a revisão mecânica e a aprovação de fabricação. A Rev04U e a Rev04V são candidatas de engenharia.

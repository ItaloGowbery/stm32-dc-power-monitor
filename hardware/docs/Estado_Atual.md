# Estado do hardware em 03/12/2026

## Rev05N · entrada integrada na PCB

A entrada de 12 V acrescenta LM74700-Q1 e MOSFET, adota um TVS bidirecional e substitui o porta-fusível grande por um conjunto SMT com cartucho removível. Os componentes foram colocados e roteados. A placa reaberta passou pelas regras executadas do DRC com zero violações. Os 77 componentes têm os mesmos identificadores de origem no esquemático e na PCB, e as 40 redes atribuídas coincidem. O ERC do esquemático registrou 0 erros e 13 avisos de redes sem pino classificado como fonte ativa. [Projeto editável](../eFuse_STM32_Rev05N.PrjPcb) · [Conferência da PCB](../validation/Conferencia_PCB_Rev05N.txt) · [Conferência do esquemático](../validation/Conferencia_Esquematico_Rev05N.txt)

A confirmação mecânica de J2, a exportação dos Gerbers e da furação da Rev05N e o ensaio físico permanecem pendentes. [Montagem e ensaios](Protecao_de_Entrada_Rev05N.md)

## Rev05M · referência com Gerbers

SW1 e SW2 usam o footprint do Alps Alpine SKHHAJA010. Os dois pads da fileira superior de cada botão carregam o sinal. Os dois da fileira inferior estão em GND. O roteamento local foi refeito com uma via adicional. O passo e a furação dos botões foram preservados. [Auditoria de montagem](Auditoria_Montagem_Rev05J.md#botões-menu-e-rearme)

O DRC da PCB reaberta registrou zero violações nas regras executadas. O ERC manteve zero erros e 12 avisos já revisados. As listas de redes do esquemático e da PCB foram conferidas, assim como a furação exportada. [Conferência e hashes](../validation/Conferencia_Arquivo_Rev05M.txt) · [Arquivos CAM](../validation/cam/Rev05M/)

## Rev05J

A tolerância do divisor anterior permitia corte por sobretensão antes de 13,2 V. A Rev05J corrige R1, R2 e R3 no esquemático, na PCB e na lista de materiais. O cálculo prevê corte por OVLO de **13,644 a 14,352 V** e habilitação por UVLO abaixo de 10,8 V. O firmware mantém o desarme por subtensão em 10,8 V e o rearme a partir de 11,4 V. [Cálculo e hipóteses](Auditoria_Requisitos_e_Calculos_Rev04.md#limiar-de-entrada) · [BOM da Rev05J](BOM_Engenharia_Rev05J.md)

O DRC nativo registrou zero violações nas regras executadas após reabrir a PCB e recalcular ambos os polígonos GND. O ERC manteve zero erros e os 12 avisos já revisados. As redes atribuídas coincidem com a Rev05H. Os Gerbers foram exportados novamente e conferidos com uma ferramenta CAM independente. [Conferência e hashes](../validation/Conferencia_Arquivo_Rev05J.txt) · [Arquivos CAM](../validation/cam/Rev05J/)

A conferência com os desenhos dos fabricantes encontrou dois pontos de montagem que exigem revisão. O footprint atual de SW1/SW2 ligaria as entradas a GND permanentemente com o botão Alps selecionado. O porta-fusível OGN exige furação maior e interfere com o corpo do borne de entrada proposto. A proteção contra polaridade invertida de todo o circuito de entrada também precisa ser fechada. [Auditoria de montagem e componentes](Auditoria_Montagem_Rev05J.md)

## Rev05H

O Altium Designer 26.10.1 registrou **zero violações nas regras executadas** após recalcular os dois polígonos GND. Uma segunda execução, após reabrir outra cópia da placa e recalcular os polígonos, também registrou zero. O relatório detalha as regras elétricas, de furação, máscara e serigrafia executadas. [DRC nativo Rev05H](../validation/DRC_Rev05H.html)

O ERC do esquemático registrou **zero erros e 12 avisos**, todos de redes sem um pino classificado como fonte ativa. O resultado já inclui a correção dos tipos elétricos de DVDT, ILM e ITIMER de U2. A comparação das redes atribuídas confirmou a correspondência de **189 terminais e 37 redes** entre esquema e PCB, aplicando o mapa dos pads da Black Pill. [ERC e conferência das redes](../validation/ERC_e_Redes_Rev05H.md)

O contorno é de 100 × 80 mm. O empilhamento nominal no CAD totaliza 1,600 mm, com núcleo FR-4 de 1,50856 mm, cobre de 35,56 µm por face e máscara nominal de 10,16 µm por face. A espessura entregue e as tolerâncias dependem do processo escolhido.

A máscara cobre as vias de roteamento nas duas faces. A regra geral de faixa de máscara entre aberturas segue em 10 mil (0,254 mm). A exceção de 7,8 mil (0,198 mm) aplica-se a pares de pads em U2, U3 e U4. As referências RVIN3, RPU1 e CDV foram reposicionadas e continuam vinculadas aos respectivos componentes.

Os Gerbers e a furação exportados pelo Altium foram lidos em ferramenta CAM independente. O contorno fecha em 100 × 80 mm. A furação contém 243 furos metalizados, incluindo 151 vias nominais de Ø0,305 mm e quatro furos de montagem de Ø3,2 mm. A equipe ainda precisa confirmar se a montagem exige furos de fixação sem metalização. [Arquivos e conferência CAM](../validation/cam/Rev05H/)

## Rev04X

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

1. Definir a montagem conjunta de J1 e F1 e fechar a proteção do circuito de entrada sob inversão de polaridade. [Auditoria de montagem](Auditoria_Montagem_Rev05J.md#proteção-na-entrada)
2. Medir a revisão física, a pinagem e o envelope dos módulos e conectores. Conferir a furação e a montagem. [Ficha de medições](Ficha_de_Medicoes_Pendentes_Rev04.md)
3. Confirmar a capacidade do processo de fabricação para duas camadas, vias metalizadas, escapes de 5 mil e faixa local de máscara de 7,8 mil. Para litografia no laboratório, definir como serão feitos os dois lados do cobre e as vias.
4. Caracterizar a corrente em regime e o pico e a duração da partida do motor de 12 V. Validar o estado seguro, o rearme, a proteção e os transitórios na saída. [Procedimento de bancada](Procedimento_de_Bancada_Rev04.md)
5. Regenerar os Gerbers e a furação da revisão aprovada após incorporar os resultados das verificações mecânicas, elétricas e de processo.

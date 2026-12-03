# Montagem e componentes da Rev05J

As posições abaixo usam a origem absoluta do Altium e unidades em milímetros. As coordenadas e dimensões foram conferidas nos registros de pads da PcbDoc. As furações foram confirmadas no Excellon exportado. O Documento Mestre pede proteção contra inversão de alimentação. O Plano Técnico propõe o fusível de 2 A e o TVS SMBJ14A como candidatos a coordenar. [Arquivos CAM](../validation/cam/Rev05J/) · [BOM de engenharia](BOM_Engenharia_Rev05J.md)

## Componentes selecionados para conferência de montagem

- **C2 e C5, Panasonic EEUFR1J470.** O eletrolítico radial tem 47 µF ±20%, 63 V, corpo Ø6,3 × 11,2 mm, terminais Ø0,5 mm a 2,5 mm e impedância máxima de 0,210 Ω a 100 kHz. Os dois footprints da Rev05J têm passo de 2,5 mm e furos de Ø0,8 mm. O terminal positivo fica no pad 1. A tensão de 63 V faz parte da escolha do componente. A faixa de operação da placa segue a da alimentação de 12 V. [Panasonic FR-A](https://industrial.panasonic.com/cdbs/www-data/pdf/RDF0000/ABA0000C1259.pdf#page=6)
- **LED1 e LED2, Kingbright APT1608LZGCK e APT1608SURCK.** Os modelos têm corpo 0603. O fabricante numera o cátodo como borne 1. No CAD da Rev05J o cátodo é o pad 2, ligado a GND. Posicionar a marca física do cátodo sobre o pad 2. Os pads da placa são de 0,90 × 0,95 mm a 1,60 mm entre centros. O padrão recomendado é 0,80 × 0,80 mm, a 1,65 mm entre centros. Conferir a montagem com o processo escolhido e testar o brilho com os resistores de 680 Ω. [LED verde](https://www.kingbrightusa.com/images/catalog/SPEC/APT1608LZGCK.pdf) · [LED vermelho](https://www.kingbrightusa.com/images/catalog/SPEC/APT1608SURCK.pdf)
- **J1/J2, Phoenix Contact 1715721 como referência.** Os furos de Ø1,3 mm a 5,08 mm atendem à furação nominal recomendada. O corpo tem 10,16 mm ao longo da linha de pinos, 9,8 mm de profundidade e 13,8 mm de altura instalada. A folga de J1 para F1 é insuficiente com o porta-fusível selecionado para avaliação. [Desenho Phoenix Contact, páginas 6 e 7](https://www.phoenixcontact.com/gb/products/1715721/pdf#page=6)

## Botões MENU e REARME

O Alps Alpine SKHHAJA010 tem corpo de 6 × 6 mm, altura de 4,3 mm, quatro pinos em malha de 6,5 × 4,5 mm e carga mínima especificada de 10 µA a 1 V. A entrada da placa usa pull-up de 10 kΩ para 3,3 V, com cerca de 330 µA ao pressionar. O desenho do fabricante une internamente os pinos de cada fileira de 6,5 mm. [Desenho 1, Alps Alpine](https://tech.alpsalpine.com/cms.media/product_catalog_ta_01_skhh_en_bf15276fa8.pdf#page=3)

| Referência | Pares físicos do botão | Redes da Rev05J nos extremos de cada par |
| --- | --- | --- |
| SW1 | X 93,75 e 100,25 em Y 49,75. Mesmo par em X na altura Y 54,25 | BTN_MENU e GND |
| SW2 | X 93,75 e 100,25 em Y 41,75. Mesmo par em X na altura Y 46,25 | BTN_REARM e GND |

Com a peça soldada na Rev05J, as duas redes de cada par ficam unidas mesmo com o botão solto. Na Rev05M, SW1 tem BTN_MENU em Y 54,25 mm e GND em Y 49,75 mm. SW2 tem BTN_REARM em Y 46,25 mm e GND em Y 41,75 mm. Cada fileira usa um par entre X 93,75 e X 100,25 mm. O teste de aceitação em bancada é entrada alta em repouso e baixa só durante o acionamento. [Conferência da Rev05M](../validation/Conferencia_Arquivo_Rev05M.txt)

Para um protótipo Rev05J já feito, deixar o botão de quatro terminais fora dos furos e usar um pulsador normalmente aberto de dois fios entre o pad de sinal e um pad GND, com os fios isolados e presos mecanicamente. [Procedimento de bancada](Procedimento_de_Bancada_Rev04.md#etapa-a---inspeção-sem-alimentação)

## Proteção na entrada

O cartucho lento de 2 A **Littelfuse 0477002.MXP** é candidato para o protótipo. O fabricante informa 400 Vcc, capacidade de interrupção de 1,5 kA a 400 Vcc, resistência fria nominal de 55,2 mΩ e I²t nominal de fusão de 9,12 A²s. A 1,5 A, a estimativa a frio é 83 mV de queda e 124 mW no cartucho. Medir a queda aquecida e coordenar a abertura com a fonte e a corrente de partida do motor. [Littelfuse série 477](https://www.littelfuse.com/assetdocs/fuse-477-datasheet?assetguid=624ac410-146d-47dc-9971-cdaaa78f2c78)

O porta-fusível **Schurter OGN 0031.8201** prevê passo de 22,5 mm e furo de Ø1,3 a 1,4 mm. A Rev05J tem passo de 22,5 mm, furos de Ø1,2 mm e F1 centrado em X 43,00 e Y 58,00. O corpo de 25 mm do suporte começa em X 30,50. Os pinos de J1 estão em X 28,50 e o corpo do borne 1715721 alcança pelo menos X 33,10 no lado de F1. Os envelopes se sobrepõem no plano da placa. Rever a distância entre J1 e F1 e a furação do suporte antes de fechar a montagem. [Schurter OGN, versão THT](https://www.schurter.com/en/datasheet/typ_OGN.pdf#page=3) · [Desenho do borne 1715721](https://www.phoenixcontact.com/gb/products/1715721/pdf#page=6)

O **Littelfuse SMBJ14A** tem tensão de trabalho de 14 V e limita a 23,2 V no ensaio de pulso especificado de 25,9 A. A energia, a impedância da fonte e a sobretensão induzida pelas conexões determinam a tensão real em U2. Com polaridade invertida em J1, D1 conduz diretamente por um caminho que passa por F1 e contorna o TPS259474L. Uma fonte limitada a 2 A pode sustentar essa corrente sem abrir o cartucho. Para fechar a proteção da placa, prever bloqueio em série a montante de D1, C2 e demais componentes de VIN_FUSED, ou demonstrar por cálculo e ensaio que outra topologia suporta toda a faixa de fontes e condições especificadas. [Littelfuse SMBJ](https://www.littelfuse.com/assetdocs/tvs-diodes-smbj-series-datasheet?assetguid=ba555e99-a12d-4f72-a0b6-86b06c67171e) · [TPS25947, proteção contra polaridade reversa](https://www.ti.com/lit/ds/symlink/tps25947.pdf#page=26)

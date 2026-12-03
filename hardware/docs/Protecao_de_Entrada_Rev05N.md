# Proteção de entrada · Rev05N

A Rev05N registra o circuito de bloqueio de polaridade invertida e define um fusível compacto. O [projeto editável](../eFuse_STM32_Rev05N.PrjPcb) reúne o esquemático e as bibliotecas. A PCB e os arquivos CAM disponíveis pertencem à Rev05M. O layout, o DRC e a conferência dos arquivos de fabricação da Rev05N ainda precisam ser concluídos para produzir o protótipo. Os ensaios seguem após a montagem.

## Requisitos e decisões

O Documento Mestre pede proteção contra inversão de alimentação. O Plano Técnico traz um fusível de 2 A e um TVS como referências para a entrada. A Rev05M liga um TVS unidirecional antes do bloqueio integrado em U2. Com J1 invertido, esse diodo pode conduzir continuamente se a fonte limitar a corrente abaixo da necessária para abrir F1. O circuito proposto usa Q4 em série para bloquear a alimentação invertida e um TVS bidirecional do lado exposto da entrada. [Auditoria da revisão anterior](Auditoria_Montagem_Rev05J.md#proteção-na-entrada)

`J1 (+) → VIN_RAW → F1 → VIN_F1 → Q4 → VIN_FUSED / TP1 → TPS259474L → carga`

| Ref. | Seleção | Ligação ou função |
| --- | --- | --- |
| F1 | Schurter UMZ 250 `3404.2419.11`, 2 A lento, 125 Vcc | Fusível com clipes SMT e cartucho substituível. Pad 1 em VIN_RAW e pad 2 em VIN_F1. [Schurter](https://www.schurter.com/en/datasheet/UMZ_250) |
| D1 | Littelfuse SMBJ14CA, DO-214AA | TVS bidirecional entre VIN_F1 e GND. Tensão de trabalho de 14 V e limitação a 23,2 V no pulso especificado de 25,9 A. [Littelfuse](https://www.littelfuse.com/assetdocs/tvs-diodes-smbj-series-datasheet?assetguid=ba555e99-a12d-4f72-a0b6-86b06c67171e) |
| U5 | TI LM74700QDBVRQ1, SOT-23-6 DBV | EN e ANODE em VIN_F1, CATHODE em VIN_FUSED, GATE em REV_GATE e VCAP em REV_VCAP. [TI](https://www.ti.com/lit/ds/symlink/lm74700-q1.pdf#page=3) |
| Q4 | Diodes DMT6007LFG-7, PowerDI3333-8 | Source nos pads 1–3 em VIN_F1, gate 4 em REV_GATE e dreno nos pads 5–8 e no pad exposto. O pad exposto é numerado como 9 no CAD e está em VIN_FUSED. [Diodes](https://www.diodes.com/datasheet/download/DMT6007LFG.pdf) |
| C8 | 100 nF, X7R, 50 V, 0805 | De VIN_F1 a GND, ao lado de U5. Verificar capacitância efetiva mínima de 22 nF nas condições de uso. [TI](https://www.ti.com/lit/ds/symlink/lm74700-q1.pdf#page=17) |
| C9 | 220 nF, X7R, 50 V, 0805 | De REV_VCAP a VIN_F1. Verificar capacitância efetiva mínima de 100 nF com a polarização e a temperatura de operação. [TI](https://www.ti.com/lit/ds/symlink/lm74700-q1.pdf#page=17) |

O diodo de corpo de Q4 tem ânodo no source e cátodo no dreno. Na partida normal ele pode conduzir enquanto C1 e C2 carregam. Em polaridade invertida ele bloqueia o caminho passivo para VIN_FUSED. O LM74700 usa a diferença entre os dois lados para regular a queda direta e descarregar o gate quando detecta reversão. A queda direta regulada típica é 20 mV. Aos 1,5 A, isso equivale a cerca de 30 mW em Q4 enquanto o controlador estiver em regulação. A coordenação da partida, da reversão com C2 carregado e dos pulsos depende da fonte, dos cabos e da carga reais. [TI, seções 6.5 e 10](https://www.ti.com/lit/ds/symlink/lm74700-q1.pdf)

O fusível especifica queda típica de 103 mV e máxima de 300 mV no ponto de 2 A. Medir a queda a 1,5 A, com F1 frio e aquecido. Usar TP1 como referência para comparar a leitura do firmware e medir J1 em paralelo para registrar a diferença. Os limiares calculados de U2 e do firmware se referem à tensão após Q4. O teste nos extremos de 10,8 e 13,2 V em J1 deve verificar se a perda do estágio interfere no requisito de faixa de alimentação. [Schurter](https://www.schurter.com/en/datasheet/UMZ_250) · [Cálculo dos limiares](Auditoria_Requisitos_e_Calculos_Rev04.md#limiar-de-entrada)

## Integração na PCB

1. Criar a PCB da Rev05N a partir de uma cópia da Rev05M e transferir o esquemático. Conferir que só D1-1 e F1-2 mudam de rede entre os pinos existentes, antes das mudanças de posicionamento. [Redes e dimensões verificadas](../validation/Conferencia_Esquematico_Rev05N.txt)
2. Posicionar F1 horizontalmente próximo do centro anterior, em X 43,00 e Y 58,00 mm. O desenho do fabricante indica 11,3 mm para o comprimento externo do conjunto e 4,2 mm para a largura. Os pads de 3,0 × 4,75 mm, com 8,5 mm entre centros, começam em X 37,25 mm nessa posição. Com o envelope de J1 até X 33,70 mm, há 3,55 mm nominais entre o corpo do borne e o primeiro pad do fusível. Conferir a orientação real do borne, o espaço para ferramenta e o acesso para retirar o cartucho. [Schurter, desenho e pads](https://www.schurter.com/en/datasheet/UMZ_250) · [Phoenix Contact](https://www.phoenixcontact.com/gb/products/1715721/pdf#page=6)
3. Colocar D1 e C8 próximos ao trecho VIN_F1, com retorno de GND curto. Colocar U5 próximo de Q4. Ligar ANODE e CATHODE diretamente junto aos pads de potência de Q4, com ramais de sense curtos. Colocar C9 junto aos pinos VCAP e ANODE. Fechar a rota de potência de F1 a U2 antes de ajustar as trilhas de sinal. [TI, recomendações de layout](https://www.ti.com/lit/ds/symlink/lm74700-q1.pdf#page=24)
4. A geometria de Q4 tem 0,23 mm de folga nominal entre os pads adjacentes de G e S no land pattern. Verificar a folga de cobre e a faixa de máscara com o fabricante antes de aceitar uma exceção localizada às regras gerais. Conferir a abertura de pasta do dreno exposto e o processo de soldagem do PowerDI3333-8. [Diodes, land pattern](https://www.diodes.com/datasheet/download/DMT6007LFG.pdf#page=7)
5. Conferir J2 com o corpo real de 1715721. Na posição da Rev05M, X 72 e Y 58 mm, o envelope estimado do borne alcança a região dos pads de RADC1 em Y 61 mm. Mover RADC1 ou o borne se a sobreposição for confirmada. Manter a derivação Kelvin do shunt e a área de acesso do cabo. [Phoenix Contact](https://www.phoenixcontact.com/gb/products/1715721/pdf#page=6)
6. Recalcular os polígonos GND, executar o DRC após reabrir a placa, comparar as redes com o esquemático e conferir os Gerbers e a furação exportados.

## Ensaios de bancada após montagem

1. Sem alimentação, verificar continuidade de J1 até F1, orientação de Q4 e U5, ausência de curto em cada ramo e polaridade dos eletrolíticos. Registrar o código, a corrente nominal e a forma de conexão da fonte e do motor.
2. Alimentar J1 com 12 V e limite de corrente baixo, sem motor. Verificar VIN_F1 e TP1. Com USB desconectado, confirmar VOUT desabilitada. Conectar USB e repetir o teste com uma carga resistiva e os comandos de habilitação e rearme. Registrar J1, VIN_F1, TP1, VOUT, EFUSE_PG e LOAD_EN.
3. Com a placa sem motor e TP1 descarregado, inverter J1 com fonte isolada e limitada. Começar em baixa tensão e subir até 12 V, depois 13,2 V se as primeiras medições estiverem dentro da expectativa. Com e sem USB, a corrente deve ficar na faixa de fuga esperada, TP1 deve permanecer próximo de 0 V e VOUT deve continuar desabilitada. Usar sondas diferenciais ou instrumentos isolados se o USB ou a fonte tiver retorno aterrado. Desligar imediatamente se a fonte entrar em limitação ou aparecer tensão negativa significativa em TP1.
4. Voltar à polaridade correta e repetir com carga resistiva até 1,5 A, dentro da capacidade nominal da fonte e da carga de ensaio. Registrar a queda em F1 e Q4 frios e após aquecimento, a tensão mínima a partir da qual o firmware mantém a carga ligada e a partida nas condições de 10,8 e 13,2 V em J1.
5. Medir a corrente de partida do motor com captura temporal, incluindo o pico e sua duração. Registrar a recuperação do eFuse, a tensão máxima em TP1 e a temperatura dos componentes. Ensaios de reversão com saída pré-carregada ou de pulsos exigem bancada instrumentada e um procedimento que limite corrente e energia. [Procedimento geral de bancada](Procedimento_de_Bancada_Rev04.md)

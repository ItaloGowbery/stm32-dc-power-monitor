# Proteção de entrada · Rev05N

A Rev05N incorpora o circuito de bloqueio de polaridade invertida e o fusível compacto ao [projeto editável do Altium](../eFuse_STM32_Rev05N.PrjPcb). O esquemático, a PCB roteada e as bibliotecas fazem parte do projeto. A placa reaberta passou no DRC nas regras executadas. Os arquivos CAM disponíveis são da Rev05M. A montagem de J2 precisa ser resolvida antes da exportação CAM da Rev05N. [Conferência da PCB](../validation/Conferencia_PCB_Rev05N.txt)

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

- F1 foi colocado horizontalmente em X 43,00 e Y 58,00 mm. Os pads de 3,0 × 4,75 mm, com 8,5 mm entre centros, começam em X 37,25 mm. Com o envelope de J1 até X 33,70 mm, há 3,55 mm nominais entre o corpo do borne e o primeiro pad do fusível. O espaço para ferramenta e retirada do cartucho será conferido na montagem. [Schurter, desenho e pads](https://www.schurter.com/en/datasheet/UMZ_250) · [Phoenix Contact](https://www.phoenixcontact.com/gb/products/1715721/pdf#page=6)
- D1, U5, Q4, C8 e C9 foram colocados e roteados. Os ramais que levam ANODE e CATHODE a Q4 foram ligados às redes de potência junto ao transistor. Foram adicionadas sete vias. A função dos pinos e os dois lados de Q4 coincidem entre o esquemático e a PCB. [Conferência das redes](../validation/Conferencia_PCB_Rev05N.txt) · [TI, recomendações de layout](https://www.ti.com/lit/ds/symlink/lm74700-q1.pdf#page=24)
- Q4 tem 0,23 mm de folga nominal entre pads adjacentes de G e S. O CAD usa uma regra restrita aos pads de Q4, com 8 mil de folga de cobre e 7,8 mil entre aberturas de máscara. Confirmar a capacidade do processo de fabricação, a abertura de pasta do dreno exposto e a montagem do PowerDI3333-8. [Diodes, land pattern](https://www.diodes.com/datasheet/download/DMT6007LFG.pdf#page=7)
- J2 continua em X 72 e Y 58 mm. O envelope nominal do borne 1715721 alcança a região de RADC1 em Y 61 mm e se aproxima da extremidade de RSH1. A solução mecânica deve preservar as ligações de medição do shunt e o acesso ao cabo. Após fechar a montagem de J2, repetir o DRC e conferir os Gerbers e a furação da nova revisão. [Phoenix Contact](https://www.phoenixcontact.com/gb/products/1715721/pdf#page=6)

## Ensaios de bancada após montagem

1. Sem alimentação, verificar continuidade de J1 até F1, orientação de Q4 e U5, ausência de curto em cada ramo e polaridade dos eletrolíticos. Registrar o código, a corrente nominal e a forma de conexão da fonte e do motor.
2. Alimentar J1 com 12 V e limite de corrente baixo, sem motor. Verificar VIN_F1 e TP1. Com USB desconectado, confirmar VOUT desabilitada. Conectar USB e repetir o teste com uma carga resistiva e os comandos de habilitação e rearme. Registrar J1, VIN_F1, TP1, VOUT, EFUSE_PG e LOAD_EN.
3. Com a placa sem motor e TP1 descarregado, inverter J1 com fonte isolada e limitada. Começar em baixa tensão e subir até 12 V, depois 13,2 V se as primeiras medições estiverem dentro da expectativa. Com e sem USB, a corrente deve ficar na faixa de fuga esperada, TP1 deve permanecer próximo de 0 V e VOUT deve continuar desabilitada. Usar sondas diferenciais ou instrumentos isolados se o USB ou a fonte tiver retorno aterrado. Desligar imediatamente se a fonte entrar em limitação ou aparecer tensão negativa significativa em TP1.
4. Voltar à polaridade correta e repetir com carga resistiva até 1,5 A, dentro da capacidade nominal da fonte e da carga de ensaio. Registrar a queda em F1 e Q4 frios e após aquecimento, a tensão mínima a partir da qual o firmware mantém a carga ligada e a partida nas condições de 10,8 e 13,2 V em J1.
5. Medir a corrente de partida do motor com captura temporal, incluindo o pico e sua duração. Registrar a recuperação do eFuse, a tensão máxima em TP1 e a temperatura dos componentes. Ensaios de reversão com saída pré-carregada ou de pulsos exigem bancada instrumentada e um procedimento que limite corrente e energia. [Procedimento geral de bancada](Procedimento_de_Bancada_Rev04.md)

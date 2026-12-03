# eFuse STM32 - Procedimento progressivo de bancada Rev. 0.4

Data: 2026-11-28
Aplicação: protótipo acadêmico de 12 V. Não executar ensaio severo sem supervisão e instrumentação adequadas.

## Instrumentos mínimos

- Fonte de bancada 0 a 15 V com limitação de corrente e indicação de tensão/corrente.
- Multímetro confiável.
- Osciloscópio com duas pontas; usar sonda diferencial para medições high-side quando necessário.
- Carga eletrônica ou resistores de potência: 120 Ω/2 W, 40 Ω/5 W, 24 Ω/10 W, 12 Ω/20 W e 8 Ω/25 W.
- Cabos curtos, fusível instalado e botão de desligamento acessível.
- Termômetro, termopar ou câmera térmica para o ensaio em 1,5 A.

## Regra de segurança

Não curto-circuitar a saída diretamente. Não travar o rotor do motor antes de validar o corte com carga controlada. A garra de terra de um osciloscópio aterrado não pode ser conectada em VIN+, VOUT+ ou nos terminais do shunt.

O ensaio de polaridade invertida em J1 depende da revisão da proteção de entrada. Na Rev05J, uma fonte invertida pode polarizar D1 diretamente, mesmo com a saída do eFuse desligada. [Coordenação entre D1 e F1](Auditoria_Montagem_Rev05J.md#proteção-na-entrada)

## Etapa 0 - Dados mecânicos sem fotografia

Para cada módulo, preencher:

| Item | Comprimento | Largura | Altura | Passo dos pinos | Distância entre fileiras | Furos: diâmetro e coordenadas | Ordem dos pinos impressa |
|---|---:|---:|---:|---:|---:|---|---|
| Black Pill | | | | | | | |
| OLED SSD1306 | | | | | | | |
| INA219, se for módulo | | | | | | | |

Usar paquímetro. Escolher uma quina como origem e medir centros, não bordas externas dos furos. Fotografias são opcionais.

## Etapa A - Inspeção sem alimentação

1. Confirmar polaridade de J1, J2, TVS, D4 e capacitores polarizados.
2. Confirmar que não existe curto entre VIN_RAW, VIN_FUSED, VOUT_EFUSE, VOUT, 3V3 e GND.
3. Medir RSH1 com método de quatro fios, se disponível; registrar resistência dos cabos separadamente.
4. Confirmar continuidade de cada terra e ausência de continuidade entre positivos independentes USB_5V e VIN_RAW.
5. Confirmar orientação e pino 1 de U2, U3, Q1 e Q2.
6. Antes de soldar SW1 e SW2, identificar os pares dos botões com o multímetro. Na Rev05M, os pares de 6,5 mm devem ficar alinhados às fileiras do footprint. Após a montagem, verificar ausência de curto direto a GND com o botão solto e continuidade ao pressionar. Depois de ligar a lógica, medir nível alto em repouso e baixo ao pressionar. Para um protótipo Rev05J com botões externos, aplicar os mesmos testes. [Mapa de contatos](Auditoria_Montagem_Rev05J.md#botões-menu-e-rearme)

Critério: nenhuma alimentação é aplicada enquanto existir curto inesperado, polaridade duvidosa ou componente sem orientação confirmada.

## Etapa B - Lógica por USB, sem 12 V

1. Desconectar motor e fonte de 12 V.
2. Alimentar somente a Black Pill por USB.
3. Medir 3V3: critério inicial 3,135 a 3,465 V.
4. Verificar que LOAD_EN inicia em LOW.
5. Ler o INA219 em 0x40 e o OLED no endereço real do módulo, tipicamente 0x3C.
6. Acionar menu, rearme e seletor, verificando níveis definidos e debounce.
7. Confirmar UART 115200 8N1 e registrar uma linha de telemetria.

Critério: falha I2C, reset ou inicialização incompleta deve manter LOAD_EN em LOW.

## Etapa C - Caminho de potência sem carga

1. Manter LOAD_EN em LOW e conectar a fonte em 0 V, limite inicial de 0,10 A.
2. Subir lentamente até 12 V.
3. Confirmar VIN_FUSED próximo de 12 V e VOUT próximo de 0 V.
4. Habilitar LOAD_EN somente por comando deliberado.
5. Confirmar rampa de VOUT próxima de 20 ms, EFUSE_PG em nível alto após a rampa e ausência de pulso na saída durante reset.
6. Remover USB com 12 V presente. VOUT deve desligar e permanecer desligado.

Registrar VIN, VOUT, 3V3, LOAD_EN, EFUSE_PG e corrente da fonte.

### Verificação do canal VIN na Rev04N

1. Com o motor desconectado e `LOAD_EN` baixo, energizar a lógica por USB. Manter `VIN_SENSE_EN` baixo e conferir `VIN_ADC` próximo de zero.
2. Habilitar `VIN_SENSE_EN` com a alimentação de 3,3 V estável e aguardar ao menos 4 ms. Comparar a amostra com o multímetro em `VIN_FUSED` (TP1) e com a tensão em `CVIN1-1`. Valores nominais em `CVIN1-1` são 0,675 V a 10,8 V, 0,713 V a 11,4 V e 0,750 V a 12 V. Registrar VDDA para a calibração.
3. Com a fonte ajustável e o motor desconectado, conferir que a saída permanece desligada durante a qualificação de VIN. Testar separadamente a necessidade de comando manual após a recuperação da alimentação.
4. Com a entrada de 12 V mantida, desconectar USB, SWD e UART. Registrar tensões residuais em 3V3 e VIN_ADC e confirmar que a carga permanece desligada. Repetir nas duas ordens de alimentação e observar as rampas com osciloscópio.

## Etapa D - Cargas resistivas progressivas

Usar fonte limitada e respeitar a potência dos resistores:

| Carga | Corrente ideal em 12 V | Potência | Uso |
|---:|---:|---:|---|
| 120 Ω | 0,10 A | 1,2 W | Primeiro teste |
| 40 Ω | 0,30 A | 3,6 W | Regime leve |
| 24 Ω | 0,50 A | 6 W | Perfil baixo |
| 12 Ω | 1,00 A | 12 W | Regime médio |
| 8 Ω | 1,50 A | 18 W | Perfil alto e ensaio térmico |

Para cada carga:

1. Iniciar com saída desligada.
2. Conectar a carga e ajustar a limitação da fonte pouco acima da corrente esperada.
3. Habilitar e registrar VIN, VOUT, corrente de referência, INA219, VADC, potência e temperatura.
4. Calcular erro absoluto e relativo.
5. Desabilitar antes de trocar a carga.

Critérios candidatos: tensão ±2%; corrente ±3% ou ±10 mA, o maior, após calibração. Nenhum componente deve exceder sua temperatura permitida.

## Etapa E - Limiares e latch-off

1. Com carga eletrônica, aproximar-se de 0,5 A por baixo e por cima para validar o limite de software baixo.
2. Repetir em torno de 1,5 A para o limite de software alto.
3. Aplicar um degrau controlado acima de 1,8 A, mantendo a fonte limitada.
4. Capturar corrente e VOUT. O TPS259474L deve abrir o circuito após o blanking aplicável e permanecer em latch-off.
5. Pressionar rearme com a falha ainda presente. O sistema deve retornar ao estado de falha, sem tentativas repetidas.
6. Remover a falha, manter LOAD_EN baixo, executar autoteste e somente então rearmar.

Registrar pico, duração, tempo entre degrau e queda de VOUT e estado de EFUSE_PG.

## Etapa F - UVLO, OVLO e Power Good

1. Usar carga resistiva de 120 Ω com potência de pelo menos 5 W. Manter o motor desconectado nesta etapa e limitar a corrente da fonte de entrada a 0,25 A.
2. Com a carga desabilitada, subir VIN de 10,8 V até 11,4 V. Registrar VIN no multímetro, VIN_ADC calibrado e o estado de PG. Testar o comando de rearme abaixo e no limiar de 11,4 V.
3. Com VIN válido e carga leve, comandar o rearme. Capturar LOAD_EN, VOUT_EFUSE (TP9) e EFUSE_PG (TP8) no osciloscópio. Registrar a tensão de TP9 quando PG for a HIGH e o atraso após a habilitação. Na Rev04P, a faixa calculada de asserção é 9,37 a 10,06 V em TP9. Registrar depois a tensão de entrada do desarme em 10,8 V e o comportamento de PG na queda da saída.
4. Na Rev05J, verificar que a carga leve permanece ligada até 13,2 V em TP1. Para isolar o OVLO de hardware, usar firmware de bancada com comando deliberado para manter LOAD_EN alto durante a rampa. Elevar TP1 lentamente até o desligamento ou até 14,6 V, o que ocorrer primeiro, e registrar o limiar. A faixa calculada de desligamento é 13,644 a 14,352 V. Retornar a 12 V e registrar a transição antes de comandar LOAD_EN baixo.
5. Com o firmware de operação, repetir a falha e confirmar que LOAD_EN fica baixo e a carga só volta após comando manual. Antes do rearme, verificar VIN válido e autoteste.
6. Não testar 23 V ou 28 V com os módulos conectados.

Comparar com os valores nominais da auditoria e registrar tolerâncias reais.

## Etapa G - Motor

Executar somente após aprovação das etapas A a F.

1. Identificar se o motor é escovado de dois fios. Se for brushless com eletrônica interna, não assumir que D4 é apropriado.
2. Com motor desacoplado mecanicamente e fonte limitada, medir corrente em vazio.
3. Medir partida com osciloscópio ou instrumento capaz de capturar pico e duração.
4. Medir condição mecânica normal de uso.
5. Medir rotor bloqueado apenas se indispensável: pulso menor que 0,5 s, corrente limitada, motor frio e operador pronto para cortar a alimentação.
6. Capturar VOUT e corrente ao desligar para verificar o diodo de roda livre e sobretensão residual.

Interromper imediatamente se houver odor, ruído anormal, aquecimento rápido, oscilação do eFuse ou tensão fora dos limites.

## Registro mínimo de cada ensaio

| Campo | Registro |
|---|---|
| Data, operador e revisão da placa | |
| Fonte, limite de corrente e cabos | |
| Carga/motor e condição mecânica | |
| VIN, VOUT, 3V3, I referência e I INA219 | |
| Estado LOAD_EN / EFUSE_PG | |
| Forma de onda e escala do osciloscópio | |
| Temperatura inicial/final | |
| Resultado esperado e observado | |
| Aprovação, falha e ação corretiva | |

Nenhum resultado deve ser marcado como aprovado sem valor medido ou captura correspondente.

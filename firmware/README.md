# Firmware do eFuse STM32

Firmware para a Black Pill STM32F411CEU6 e a PCB de uma camada `4768b8b`. O código configura os periféricos por registradores com os cabeçalhos CMSIS. `PA3/VIN_SENSE_EN` começa em nível baixo e habilita o circuito que mede VIN após a inicialização. [Guia de hardware](../hardware/docs/Pinagem_e_Estados.md)

O build padrão `0.2.0` usa o diagnóstico M2, com `PA8/LOAD_EN` em nível baixo durante toda a sessão. O build separado `0.5.1` usa o perfil `M5-BENCH`, com proteção, rearme, display, telemetria e suporte à calibração por placa. O comando `make -C firmware test` verifica os builds nominais e a ferramenta de calibração. [Procedimento de calibração](calibration/README.md)

## Ferramentas usadas na verificação

| Ferramenta | Versão ou revisão |
| --- | --- |
| Arm GNU Toolchain `arm-none-eabi` | 14.2.Rel1, GCC 14.2.1 |
| GNU Make | 4.4.1 |
| Python | 3.12, necessário ao Makefile e aos testes |
| CMSIS Core | Arm CMSIS 6.2.0, commit `6f0a58d01aa9bd2feba212097f9afe7acd991d52` |
| CMSIS Device STM32F4 | ST v2.6.11, commit `0fa0e489e053fa1ca7790bb40b4d76458f64c55d` |
| Unicorn | 2.1.4, necessário apenas aos testes |

Coloque `arm-none-eabi-gcc`, GNU Make e Python no `PATH`. No Windows, os binários de Make estão disponíveis no [xPack Windows Build Tools](https://github.com/xpack-dev-tools/windows-build-tools-xpack). Baixe a distribuição `arm-none-eabi` na [página da Arm](https://developer.arm.com/downloads/-/arm-gnu-toolchain-downloads).

## Compilar

No PowerShell, a partir da raiz deste repositório, baixe as duas dependências nas pastas ao lado do checkout e aponte para seus diretórios de cabeçalhos.

```powershell
git clone --depth 1 --branch v6.2.0 https://github.com/ARM-software/CMSIS_6.git ../cmsis-core-6.2.0
git clone --depth 1 --branch v2.6.11 https://github.com/STMicroelectronics/cmsis-device-f4.git ../cmsis-device-f4-2.6.11
$env:CMSIS_CORE = (Resolve-Path ../cmsis-core-6.2.0/CMSIS/Core/Include).Path.Replace('\', '/')
$env:CMSIS_DEVICE = (Resolve-Path ../cmsis-device-f4-2.6.11/Include).Path.Replace('\', '/')
make -C firmware -j4 build
```

No Linux, exporte `CMSIS_CORE` e `CMSIS_DEVICE` com os mesmos caminhos de cabeçalhos e use o mesmo comando Make. Os artefatos ficam em `firmware/build/`: `efuse-stm32.elf`, `efuse-stm32.hex`, `efuse-stm32.bin` e `efuse-stm32.map`.

## Testar no computador

Instale `unicorn==2.1.4` no ambiente Python que o Make usará e execute `make -C firmware test`. Os testes executam os binários ARM com modelos dos registradores. Conferem inicialização segura, aquisição, proteção, conteúdo enviado ao OLED, cálculo de energia e saída CSV. O GCC evita a conversão de desvios em instruções condicionais para manter a execução do mesmo binário no emulador com os interceptadores de E/S. A temporização física e o comportamento elétrico serão medidos no protótipo. [Registro da limitação do Unicorn](https://github.com/unicorn-engine/unicorn/issues/2309)

```powershell
python -m pip install unicorn==2.1.4
make -C firmware test
```

Quando o executável de Python no `PATH` tiver outro nome, use `PYTHON=python3` na linha do Make ou aponte para o Python do ambiente de testes.

## Primeira sessão de bancada

1. Deixe a fonte de 12 V de J1 e o motor de J2 desconectados. Alimente a lógica pelo USB da Black Pill.
2. Use J6 para SWDIO, SWCLK, reset e GND. Ligue VTREF à entrada de referência do programador, se disponível. Confira a pinagem do ST-Link antes de ligar.
3. Com um ST-Link reconhecido e OpenOCD disponível, execute `make -C firmware flash`. O alvo grava o ELF, verifica a gravação e reinicia a placa. Para depurar, inicie `make -C firmware debug` e conecte `arm-none-eabi-gdb firmware/build/efuse-stm32.elf` a `localhost:3333` com `target remote :3333`.
4. Em J5, cruze TX/RX com o adaptador USB-TTL de 3,3 V, faça GND comum e deixe VCC do adaptador desconectado. Abra o terminal em 115200 bit/s, 8N1. Reinicie a placa e capture uma linha `BOOT`.
5. Meça TP7 em relação a TP4 ao energizar, durante reset e após o boot. O esperado é nível baixo em toda a sequência. Registre a captura, o commit do firmware e a revisão física da placa.

Exemplo de mensagem para reset solicitado por software. O código imprime todas as flags presentes e o valor bruto de `RCC_CSR`.

```text
BOOT fw=0.2.0 hw=4768b8b phase=M2 load=OFF reset=SOFTWARE rcc_csr=0x10000000
```

## Diagnóstico de aquisição

A UART emite uma linha `ACQ` por segundo. Os campos `vin_mv` e `vout_adc_mv` vêm dos canais PA2 e PA0. A referência `vdda_mv` é calculada com a calibração de fábrica de VREFINT. Use os coeficientes nominais dos divisores como ponto de partida e compare com o multímetro em TP1 e J2. A função de leitura de VIN respeita uma espera de cinco ticks de 1 ms após PA3 subir.

O INA219 em `0x40` usa conversões disparadas de 12 bits, faixa de shunt ±160 mV e `CAL=8192`. `vout_mv` é a leitura do barramento do INA219. `shunt_ua` calcula a corrente pelo shunt de 50 mΩ. `register_ua` traz a corrente calculada pelo próprio sensor. A linha só inclui os campos de uma medição quando seu status é `OK`. O firmware tenta reconfigurar o INA219 no próximo ciclo após erro de aquisição.

O campo `oled_ack` mostra a resposta ao endereço `0x3c` ou `0x3d`, `BOTH`, `ABSENT` ou `I2C_ERROR`. No M2, esse reconhecimento confirma a resposta no endereço.

Para verificar o I²C, mantenha J1 e J2 desconectados. Confirme 3,3 V, a ordem do conector OLED e os pull-ups. Observe TP5 e TP6 durante uma linha `ACQ` e capture a taxa de 100 kHz. A leitura do INA219 usa STOP e novo START entre a seleção do registrador e a leitura, aproveitando a retenção do ponteiro e evitando a condição de START repetido da errata ES0287. [INA219](https://www.ti.com/lit/ds/symlink/ina219.pdf) · [Erratas STM32F411](https://www.st.com/resource/en/errata_sheet/es0287-.pdf)

Para validar VIN no protótipo, mantenha o motor desconectado e use a fonte de bancada limitada conforme o roteiro. Compare `vin_mv` com TP1 e confira TP7 em nível baixo. Registre os resultados antes de usar os valores para desarme. [Roteiro de bancada da placa](../hardware/docs/Validacao_de_Bancada.md)

O ciclo de 1 s existe para diagnóstico com a carga desligada. A amostragem rápida tem um build separado nos procedimentos a seguir.

## Controle e rearme de bancada · M5

```powershell
make -C firmware control
```

O artefato nominal do ensaio fica em `firmware/build/control/efuse-stm32.hex`. No boot, a UART identifica `phase=M5-BENCH`. Para gravar o ELF desse perfil, use `make -C firmware CONTROL=1 flash` durante o ensaio. O comando `make -C firmware flash` grava o perfil M2.

- Em repouso, `LOAD_EN` está em LOW. Para começar uma tentativa, o firmware exige VIN entre 11,4 e 13,2 V, PG baixo, uma amostra de corrente recente, inicialização do OLED em um único endereço ativo e um seletor estável. Só aceita SW2 após detectar o botão solto, pressionado e solto novamente.
- Na partida, `LOAD_EN` pode ir a HIGH por comando manual. A janela provisória para PG é de 60 ms. Os limites de corrente e de VIN continuam ativos nessa janela. Em funcionamento, o firmware desarma por corrente no limite selecionado, VIN abaixo de 10,8 V ou acima de 13,2 V, perda de PG, mudança estável do seletor ou leitura inválida ou vencida. Após o corte, mantém a primeira causa até autorizar nova tentativa.
- Os valores iniciais de 25 ms para o debounce, 50 ms em OFF antes de rearmar e 30 ms de qualificação de VIN são parâmetros de bancada. Antes de fechar a revisão, meça `EN_UVLO` abaixo de 0,45 V em JP15 e confira o tempo em OFF, a descarga da saída e o prazo para PG com a carga de teste.
- A amostra tem período planejado de 4 ms. O SysTick verifica a proteção a cada 1 ms e derruba PA8 se a amostra atingir 8 ticks de idade. O IWDG funciona como supervisão adicional, com 100 ms nominais a 32 kHz. O tempo real de reset depende de LSI.
- A supervisão adiciona uma leitura de registrador a cada quatro amostras, alternando a conferência de `CAL` e a comparação entre corrente do registrador e corrente calculada pelo shunt da mesma conversão. Cada conferência se repete a cada 32 ms na cadência nominal. A comparação usa valores assinados antes do ajuste por placa, com tolerância de 200 µA. A perda de `CAL` ou a divergência torna a medição inválida. Com a saída ativa, o circuito desarma por `SENSOR` e aguarda novo rearme manual mesmo após reconfigurar o INA219. [Relação entre os registradores no datasheet do INA219](https://www.ti.com/lit/ds/symlink/ina219.pdf#page=12)
- SW3 fechado seleciona 500 mA e SW3 aberto seleciona 1500 mA. O LED verde indica saída confirmada e o vermelho indica falha travada. A montagem inicial deixa o conjunto do buzzer (BZ1, Q3 e RBZ) sem solda e o firmware mantém PB10 em LOW. As escalas começam com os valores nominais. O build com `CALIBRATED=1` usa coeficientes locais de VIN, VOUT e corrente.

Comece pelo perfil M2 com USB apenas. Depois, no perfil de controle, mantenha o motor fora do circuito e use uma fonte limitada e carga de teste no laboratório. Registre TP1, TP7, TP8, TP2 e a corrente. A confirmação dos **10 ms** até o comando de corte, o comportamento físico de reset/IWDG e a partida do motor exigem medição no protótipo. Faça depuração com breakpoint com a carga desconectada. [Roteiro de bancada](../hardware/docs/Validacao_de_Bancada.md) · [Manual do STM32F411](https://www.st.com/en/microcontrollers-microprocessors/stm32f411/documentation.html) · [TPS25947](https://www.ti.com/lit/ds/symlink/tps25947.pdf)

## Display e energia

- SW1/MENU alterna entre VOUT, corrente e potência e entre energia acumulada, limite e VIN. O estado da saída e a causa de desarme aparecem na primeira linha. Os campos de medição exibem traços quando inválidos.
- A configuração inicial assume SSD1306 I²C com bomba de carga interna e painel **128 × 64**. Para um exemplar **128 × 32**, compile com `make -C firmware OLED_ROWS=32 control` e use `make -C firmware CONTROL=1 OLED_ROWS=32 flash` no ensaio. O HEX fica em `firmware/build/control-32/`. Confirme a resolução e a ordem dos pinos no próprio módulo antes de ligar. [Datasheet SSD1306](https://cdn-shop.adafruit.com/datasheets/SSD1306.pdf)
- O OLED compartilha o I²C de 100 kHz com o INA219. Durante a conversão do INA219, o firmware pode enviar uma atualização de quatro colunas ou um comando curto, com limite de dois ticks por escrita. As mudanças de estado têm prioridade na tela. A inicialização completa mantém a saída bloqueada e pode levar mais de um segundo. Em operação, a perda isolada do OLED gera um evento e os LEDs continuam indicando o estado. Se o problema também invalidar as medições, a proteção desarma.
- A potência é o produto de VOUT pela corrente com sinal. A energia soma a potência positiva em intervalos válidos consecutivos durante `ON`. O cálculo usa o tempo entre amostras e preserva a fração inferior a 1 µWh. O total em RAM permanece entre desarme e rearme, volta a zero ao reiniciar o STM32 e ignora lacunas de aquisição.

## Telemetria CSV v1

Capture a UART em 115200 bit/s, 8N1 a partir do reset. A linha `BOOT` registra as versões, a causa do reset e `cal=` com a indicação nominal ou o ID do perfil. Preserve o arquivo bruto para identificar cada sessão e importe a partir do cabeçalho CSV. O firmware produz amostras a cada 100 ms em condições normais e dá prioridade a eventos de transição, OLED e lacunas de aquisição.

```csv
t_ms,kind,vin_mv,vout_mv,i_ma,p_mw,e_uwh,lim_ma,state,cause,valid,seq
1600,SAMPLE,11997,11800,500,5900,312,1500,ON,NONE,3,21
1607,EVENT,11997,11652,1512,17618,319,1500,TRIP,OC,3,22
```

As unidades estão no cabeçalho. `t_ms` conta desde o boot, `valid` soma 1 para VIN válida e 2 para VOUT e corrente válidas, e os campos inválidos ficam vazios. `seq` permite detectar perdas na fila. Os eventos auxiliares incluem `RESET`, `GAP`, `OLED_LOST`, `OLED_OK` e `ENERGY_MAX`. Para o INA219, `INA_CAL` indica valor inesperado no registrador de calibração e `INA_MISMATCH` indica divergência entre as leituras de corrente da mesma conversão. O evento de desarme registra a causa de proteção.

O log da UART e as capturas do osciloscópio podem ser analisados para conferir a energia em 10 minutos e o tempo até a queda de TP7 no ensaio de sobrecorrente. [Ferramenta de análise e exemplos](bench/README.md)

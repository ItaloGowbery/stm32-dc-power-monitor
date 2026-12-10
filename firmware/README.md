# Firmware do eFuse STM32

Versão `0.2.0` de aquisição para a Black Pill STM32F411CEU6 e a PCB de uma camada `4768b8b`. O código configura os periféricos por registradores com os cabeçalhos CMSIS. `PA8/LOAD_EN` fica em nível baixo durante toda esta etapa. `PA3/VIN_SENSE_EN` começa em nível baixo e habilita o circuito que mede VIN após a inicialização. A pinagem da montagem está no [guia de hardware](../hardware/docs/Pinagem_e_Estados.md).

O build padrão continua em modo de diagnóstico M2. O build separado `M3-BENCH` implementa proteção e rearme para ensaio supervisionado. O comando `make -C firmware test` compila os dois perfis e executa a validação em computador.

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

Instale `unicorn==2.1.4` no ambiente Python que o Make usará e execute `make -C firmware test`. Os testes executam o binário ARM com modelos dos registradores. Conferem a inicialização segura, o registro de boot, as sequências do I²C, as conversões do ADC e os casos de NACK, leitura inválida, perda da calibração e timeout. A temporização física e o comportamento elétrico serão medidos no protótipo.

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

O campo `oled_ack` mostra a resposta ao endereço `0x3c` ou `0x3d`, `BOTH`, `ABSENT` ou `I2C_ERROR`. O reconhecimento confirma um ACK no endereço. A inicialização e o desenho no display ficam para a etapa de interface.

Para verificar o I²C, mantenha J1 e J2 desconectados. Confirme 3,3 V, a ordem do conector OLED e os pull-ups. Observe TP5 e TP6 durante uma linha `ACQ` e capture a taxa de 100 kHz. A leitura do INA219 usa STOP e novo START entre a seleção do registrador e a leitura, aproveitando a retenção do ponteiro e evitando a condição de START repetido da errata ES0287. [INA219](https://www.ti.com/lit/ds/symlink/ina219.pdf) · [Erratas STM32F411](https://www.st.com/resource/en/errata_sheet/es0287-.pdf)

Para validar VIN no protótipo, mantenha o motor desconectado e use a fonte de bancada limitada conforme o roteiro. Compare `vin_mv` com TP1 e confira TP7 em nível baixo. Registre os resultados antes de usar os valores para desarme. [Roteiro de bancada da placa](../hardware/docs/Validacao_de_Bancada.md)

O ciclo de 1 s existe para diagnóstico com a carga desligada. A amostragem rápida tem um build separado nos procedimentos a seguir.

## Controle e rearme de bancada · M3

```powershell
make -C firmware control
```

O artefato do ensaio fica em `firmware/build/control/efuse-stm32.hex`. No boot, a UART identifica `phase=M3-BENCH`. Para gravar o ELF desse perfil, use `make -C firmware CONTROL=1 flash` apenas na sessão de bancada. `make -C firmware flash` continua gravando o perfil M2.

- Em repouso, `LOAD_EN` está em LOW. Para começar uma tentativa, o firmware exige VIN entre 11,4 e 13,2 V, PG baixo, uma amostra de corrente recente, um único endereço de OLED respondendo e um seletor estável. Só aceita SW2 após detectar o botão solto, pressionado e solto novamente.
- Na partida, `LOAD_EN` pode ir a HIGH por comando manual. A janela provisória para PG é de 60 ms. Os limites de corrente e de VIN continuam ativos nessa janela. Em funcionamento, o firmware desarma por corrente no limite selecionado, VIN abaixo de 10,8 V ou acima de 13,2 V, perda de PG, mudança estável do seletor ou leitura inválida ou vencida. Após o corte, mantém a primeira causa até autorizar nova tentativa.
- Os valores iniciais de 25 ms para o debounce, 50 ms em OFF antes de rearmar e 30 ms de qualificação de VIN são parâmetros de bancada. Antes de fechar a revisão, meça `EN_UVLO` abaixo de 0,45 V em JP15 e confira o tempo em OFF, a descarga da saída e o prazo para PG com a carga de teste.
- A amostra tem período planejado de 4 ms. O SysTick verifica a proteção a cada 1 ms e derruba PA8 se a amostra atingir 8 ticks de idade. O IWDG funciona como supervisão adicional, com 100 ms nominais a 32 kHz. O tempo real de reset depende de LSI. A fila de mensagens periódicas e as atualizações gráficas do OLED entram na próxima etapa.
- SW3 fechado seleciona 500 mA e SW3 aberto seleciona 1500 mA. A UART mostra transições em linhas `STATE` com estado, causa e limite. A tela permanece identificada por ACK. Nesta fase, as escalas de VIN e do shunt usam valores nominais para conferência.

Comece pelo perfil M2 com USB apenas. Depois, para medir o M3, mantenha o motor fora do circuito e use uma fonte limitada e carga de teste no laboratório. Vá registrando TP1, TP7, TP8, TP2 e corrente. A confirmação dos **10 ms** até o comando de corte, o comportamento físico de reset/IWDG e a partida do motor exigem medição no protótipo. Faça depuração com breakpoint com a carga desconectada. [Roteiro de bancada](../hardware/docs/Validacao_de_Bancada.md) · [Manual do STM32F411](https://www.st.com/en/microcontrollers-microprocessors/stm32f411/documentation.html) · [TPS25947](https://www.ti.com/lit/ds/symlink/tps25947.pdf)

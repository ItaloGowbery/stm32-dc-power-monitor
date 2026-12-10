# Firmware do eFuse STM32

Base M1 para a Black Pill STM32F411CEU6 e a PCB de uma camada `4768b8b`. O código configura os periféricos por registradores com os cabeçalhos CMSIS. Já implementa inicialização, base de tempo e registro pela UART. `PA8/LOAD_EN` e `PA3/VIN_SENSE_EN` permanecem em nível baixo durante toda esta etapa. A pinagem da montagem está no [guia de hardware](../hardware/docs/Pinagem_e_Estados.md).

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

Instale `unicorn==2.1.4` no ambiente Python que o Make usará e execute `make -C firmware test`. Os testes executam o binário ARM e observam escritas nos registradores simulados de GPIO, clock, USART, SysTick e reset. Eles conferem a ordem de inicialização segura, a mensagem de boot e os caminhos com falha de relógio ou HardFault. A temporização física e o comportamento elétrico serão medidos no protótipo.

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
BOOT fw=0.1.0 hw=4768b8b phase=M1 load=OFF reset=SOFTWARE rcc_csr=0x10000000
```

A próxima integração do plano abrange I²C1, INA219, ADC e identificação do OLED. A UART deste estágio informa o boot. A telemetria CSV vem na etapa de interface.

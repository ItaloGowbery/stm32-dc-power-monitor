# Calibração de bancada por placa

O perfil é identificado no boot da UART e fica associado ao exemplar medido. Compare a tensão e a corrente com instrumentos de referência e guarde o CSV, o log serial e o cabeçalho gerado junto da ficha de bancada. Registre a identificação física da placa, o commit do firmware, a temperatura, os instrumentos e a faixa utilizada. [Pontos de medida e ficha](../../hardware/docs/Validacao_de_Bancada.md#como-conferir-a-precisão-das-leituras)

## 1. Colete a referência e a leitura nominal

Use a sequência de bancada com o motor desconectado, fonte limitada e carga de teste. Capture a UART a 115200 bit/s, 8N1 e espere a leitura estabilizar em cada ponto. Use a mediana de várias leituras consecutivas válidas por ponto e anote o valor do instrumento na mesma condição.

| Canal | Leitura do STM32 | Referência e pontos iniciais |
| --- | --- | --- |
| `vin_mv` | Campo `vin_mv` do diagnóstico M2 com saída desabilitada. Use linhas com `adc=OK`. | Multímetro em TP1. Ajuste em cerca de 10,0 e 13,0 V. Confira em 10,8, 11,4 e 12,0 V em coletas separadas. |
| `vout_mv` | Campo `vout_mv` do CSV do perfil de bancada com `cal=nominal`. Use `valid=3`. | Multímetro nos bornes J2. Ajuste em dois pontos com pelo menos 100 mV de diferença entre as duas tensões de saída. Confira em 0,25, 0,90 e 1,40 A, a frio e a quente. Use o valor medido de tensão em cada ponto. |
| `current_ua` | Campo `i_ma` do mesmo CSV, multiplicado por 1.000. | Amperímetro de referência. Ajuste perto de zero e em torno de 1,20 A. Confira em 0,25, 0,90 e 1,40 A, a frio e a quente. |

Salve um CSV UTF-8 com vírgulas, valores inteiros em mV ou µA e o cabeçalho abaixo. Use `fit` para pontos de ajuste, `cold` para conferências a frio e `warm` para conferências após aquecimento. Use um identificador único de ponto dentro de cada canal. São exigidos ao menos dois pontos de ajuste por canal e três referências distintas por conjunto de conferência. VIN exige conferência a frio. VOUT e corrente exigem as duas condições.

```csv
channel,stage,point,device,reference
```

## 2. Ajuste e compile

Na raiz do repositório, rode o ajuste com um identificador do exemplar. A ferramenta calcula ganho e offset para VIN e corrente, e só ganho para VOUT. A coluna `resultado` usa ±2% para tensão e, para corrente, o maior entre ±3% e ±10 mA. A ferramenta exporta os coeficientes quando os pontos de conferência passam com a correção calculada.

```powershell
python firmware/calibration/fit.py fit medidas_nominais.csv --board placa01 --header firmware/calibration/local.h > conferencias_previstas.csv
make -C firmware CALIBRATED=1 control
```

O campo de boot `cal=` inclui o ID da placa e uma abreviação do hash do CSV usado. O arquivo `local.h` é local à montagem e fica fora do Git. A ferramenta preserva o cabeçalho existente. Para recalibrar, guarde o cabeçalho anterior com o respectivo CSV e use um destino livre. A compilação de bancada calibrada fica em `firmware/build/control-cal/`. Para o OLED de 128 × 32, acrescente `OLED_ROWS=32` e a saída ficará em `firmware/build/control-32-cal/`.

Os ajustes afetam as leituras apresentadas e os valores de VIN e corrente usados pela proteção. Os limites de proteção continuam definidos no firmware. `vout_adc_mv` e `register_ua` continuam disponíveis no diagnóstico para comparação pela escala nominal do ADC auxiliar e do registrador de corrente do INA219. [Registradores de medição do INA219](https://www.ti.com/lit/ds/symlink/ina219.pdf)

## 3. Confira após gravar

1. Grave o diagnóstico calibrado com `make -C firmware CALIBRATED=1 flash` para conferir VIN com saída desabilitada. Compare TP1 com o campo `vin_mv`.
2. Grave o perfil de controle com `make -C firmware CONTROL=1 CALIBRATED=1 flash` sob supervisão e repita as medidas de VOUT e corrente com carga resistiva. Acrescente `OLED_ROWS=32` na gravação se essa for a variante do módulo.
3. Capture um log separado por boot e confirme o mesmo ID `cal=` nas duas gravações. Preencha um novo CSV com os pares efetivamente medidos nos pontos `cold` e `warm`. Use o log da sessão de controle para confirmar o perfil do relatório.
4. Rode a verificação com o identificador exato do boot e guarde o CSV de resultados. Repita os ensaios dos limiares, de rearme e de tempo de corte com a calibração aplicada. [Ensaios de proteção](../../hardware/docs/Validacao_de_Bancada.md#como-conferir-os-limites-e-o-rearme)

```powershell
python firmware/calibration/fit.py verify medidas_calibradas.csv --profile placa01-IDENTIFICADOR --boot-log uart_controle.txt > conferencias_medidas.csv
```

A verificação retorna código 1 se houver medições fora da tolerância, pontos insuficientes ou divergência no identificador. A conferência projetada do passo 2 usa os dados nominais. O relatório com as novas medidas do passo 3 registra o desempenho do exemplar após gravação.

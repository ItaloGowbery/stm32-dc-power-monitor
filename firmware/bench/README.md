# Análise das capturas de bancada

A ferramenta abre os arquivos exportados pela UART e pelo osciloscópio. O relatório JSON identifica cada arquivo pelo SHA-256. Preserve também a captura original, a configuração dos instrumentos, a revisão da placa e as condições do ensaio. Rode os comandos na raiz do repositório com Python 3.12. [Montagem e roteiro de bancada](../../hardware/docs/Validacao_de_Bancada.md)

## Energia em carga estável · T04

1. Com a carga resistiva e o motor desconectado, capture a UART desde a linha `BOOT` em 115200 bit/s, 8N1. Use um arquivo de texto UTF-8 por sessão. Mantenha o teste alguns segundos além de 10 minutos para garantir que o log contenha a janela completa em `ON`.
2. Registre a potência média de referência da carga com instrumento independente. Em carga estável, use a tensão e a corrente medidas nos terminais da carga para calcular a potência. Use a mesma janela temporal para a referência e a análise.
3. Rode a análise com a potência em watts. Use `--from-ms` para começar após a estabilização, com o tempo relativo ao boot. No comando abaixo, 6 W e 15.000 ms servem como exemplos.

```powershell
python firmware/bench/analyze.py energy uart.txt --reference-w 6 --from-ms 15000 > resultado_t04.json
```

O relatório mostra o início e o fim usados, os Wh de referência e do firmware e o erro percentual. A janela vai da primeira amostra válida em `ON` a partir do início indicado até a primeira amostra que completa pelo menos 600 s. A meta é **±5%**. Perda de registros, amostras inválidas e interrupções deixam a comparação inconclusiva.

## Tempo de comando do corte por sobrecorrente · T05

1. Capture um degrau de corrente por arquivo com a carga de teste. Inclua um trecho antes do degrau, com a corrente abaixo do limite e TP7 em nível alto. Registre a corrente, TP7 (`LOAD_EN`) e TP2 (`VOUT`) na mesma base de tempo. Execute os ensaios nos dois modos e repita com atividade no OLED e consultas auxiliares ao INA219.
2. Preserve o CSV bruto do osciloscópio. Em uma cópia, use vírgulas entre colunas e ponto decimal. Identifique o tempo em segundos, a corrente em ampères e as duas tensões em volts com os cabeçalhos abaixo. Converta o sinal da sonda de corrente para ampères antes de usar a ferramenta.

```csv
t_s,i_a,load_en_v,vout_v
```

3. Rode um comando por limite selecionado. Passe as capturas daquele limite no mesmo comando. Por padrão, a borda de descida de TP7 é medida em 1,65 V. Se necessário, use `--load-en-v` com o nível definido no ensaio. Para registrar a queda em TP2, use `--vout-below-v` com a tensão de referência adotada. A meta de 10 ms usa TP7.

```powershell
python firmware/bench/analyze.py cutoff degrau_500_01.csv degrau_500_02.csv --limit-a 0.5 --vout-below-v 2 > resultado_t05_500.json
python firmware/bench/analyze.py cutoff degrau_1500_01.csv degrau_1500_02.csv --limit-a 1.5 --vout-below-v 2 > resultado_t05_1500.json
```

O relatório estima o atraso entre os cruzamentos e informa o menor e o maior atraso permitidos pelos instantes amostrados. A captura fica dentro da meta quando o intervalo inteiro está em **até 10 ms**. Se o intervalo abranger a meta, repita o ensaio com maior resolução temporal. Capture também a UART para identificar a causa `OC` e use degraus menores para medir a tolerância do limiar, conforme o roteiro.

Os comandos retornam **0** quando todas as medições atendem à meta, **1** quando alguma medida fica fora da meta e **2** quando os dados disponíveis deixam o resultado inconclusivo ou o arquivo é inválido. Erros de formato são informados no terminal.

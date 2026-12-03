# Bibliotecas Altium

As bibliotecas eFuse_STM32_Standard.SchLib e eFuse_STM32_Standard.PcbLib contêm os símbolos e footprints de uso local do projeto. As associações no esquemático usam os nomes dos arquivos de biblioteca. Se uma biblioteca não aparecer em **Available Libraries**, adicione-a ao projeto e revise o modelo no **Footprint Manager**. [Documentação do Altium](https://www.altium.com/documentation/altium-designer/components-libraries/file-based-libraries/schematic)

## U2 · TPS259474LRPWR

O projeto usa o land pattern RPW0010A-MFG. Os arquivos de PCB já contêm o footprint de U2. A biblioteca externa é necessária para uma nova inserção ou atualização do modelo.

1. Baixe o arquivo TIDMAO0.ZIP na seção **Design files** do projeto de referência da TI. [TIDA-010231](https://www.ti.com/tool/TIDA-010231) · [Download CAD](https://www.ti.com/lit/zip/TIDMAO0)
2. Extraia e abra o TIDA-010231_PCB.PcbDoc no Altium. Use **Design → Make PCB Library** para extrair os footprints. No painel **PCB Library**, localize RPW0010A-MFG e copie apenas esse footprint para uma nova biblioteca local chamada TI_RPW0010A_Official.PcbLib.
3. Salve a biblioteca nesta pasta e adicione-a ao projeto ou instale-a em **Available Libraries**. Em U2, mantenha RPW0010A-MFG e o mapa direto dos pinos 1 a 10. Confira cobre, máscara, pasta e pino 1 com o desenho RPW0010A. [Datasheet TPS25947](https://www.ti.com/lit/ds/symlink/tps25947.pdf)
4. Execute **Validate PCB Project** e revise qualquer ECO antes de aplicá-la.

O pacote CAD original é fornecido pela Texas Instruments e segue seus termos. [Aviso da TI](https://www.ti.com/legal/important-notice-and-disclaimer.html)

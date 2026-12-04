# PCB de uma camada de cobre

A revisão de uma camada atende à alteração solicitada para o projeto. O cobre está na face inferior. A base editável reaproveita o esquemático, as bibliotecas e os componentes da Rev05N. Abra o arquivo de projeto principal pelo menu **File → Open Project** do Altium Designer. [Projeto de uma camada](../eFuse_STM32_Uma_Camada.PrjPcb) · [Lista completa de materiais](BOM_Engenharia_Uma_Camada.md)

## Estado do arquivo

- O empilhamento foi configurado e salvo no Altium Designer 26.10.1 com **Bottom Layer** como a única camada de sinal. A base retém o contorno de 100 × 80 mm, o substrato FR-4 e cobre nominal de 1 oz. Espessura e tolerâncias devem ser combinadas com quem fabricará a placa.
- A PCB mantém 77 referências, 40 redes elétricas atribuídas, 212 pontos de solda ligados a essas redes no CAD e quatro furos mecânicos. As linhas finas de conexão indicam as ligações a desenhar durante o roteamento.
- Componentes de montagem em superfície ficam na face inferior. Os componentes de terminais passantes ficam na face superior, com solda no cobre inferior. A face superior também pode ter identificação das peças.
- O roteamento e os planos de cobre da Rev05N foram retirados desta variante para que o novo posicionamento e traçado possam ser feitos juntos. A Rev05N de duas camadas continua disponível como referência. [Conferência da Rev05N](../validation/Conferencia_PCB_Rev05N.txt)

## Sequência para finalizar

1. Confirmar as dimensões e a ordem dos pinos da Black Pill e do OLED. Verificar a posição dos bornes, o acesso aos cabos e ao fusível F1 e a visibilidade dos LEDs. A montagem pode precisar de espaçadores para dar acesso à parte de baixo.
2. Confirmar a largura e a distância mínimas entre trilhas, os diâmetros de furo e o método de solda do laboratório. Os pads do eFuse U2 têm passo de 0,45 mm. Q4 tem aproximadamente 0,23 mm entre pads adjacentes de gate e source. Esses dois componentes precisam de atenção especial se a PCB for produzida por litografia e montada à mão. [Encapsulamento U2](https://www.ti.com/lit/ds/symlink/tps25947.pdf) · [Encapsulamento Q4](https://www.diodes.com/datasheet/download/DMT6007LFG.pdf)
3. Roteie primeiro a entrada, as proteções, o resistor de medição e a saída para o motor. Mantenha as duas ligações de medição curtas e conectadas diretamente aos terminais de RSH1. Depois faça as ligações de controle, comunicação, alimentação de 3,3 V e terra.
4. Onde duas ligações precisarem cruzar, use um jumper de fio isolado na face superior com os dois pontos soldados na face inferior. Registre cada jumper no esquemático, na PCB e na lista de materiais para que as verificações do Altium incluam essa conexão. A quantidade depende do roteamento.
5. Execute a verificação de regras do Altium após o roteamento. Confira a continuidade elétrica, o retorno do motor, os furos, as aberturas da máscara de solda e a orientação da montagem. Gere o arquivo de cobre inferior, o contorno e a furação da revisão de uma camada. [Pilha de uma camada no Altium](https://www.altium.com/documentation/altium-designer/pcb/defining-layer-stack#defining-a-single-layer-pcb)
6. Meça a corrente do motor durante a partida e em funcionamento. Após a montagem, teste a placa com fonte limitada em corrente e carga de teste antes de conectar o motor. [Ficha de medições](Ficha_de_Medicoes_Pendentes_Rev04.md) · [Procedimento de bancada](Procedimento_de_Bancada_Rev04.md)

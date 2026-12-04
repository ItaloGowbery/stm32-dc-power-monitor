# PCB de uma camada de cobre

A revisão de uma camada atende à alteração solicitada para o projeto. O cobre está na face inferior. A base editável reaproveita o esquemático, as bibliotecas e os componentes da Rev05N. Abra o arquivo de projeto principal pelo menu **File → Open Project** do Altium Designer. [Projeto de uma camada](../eFuse_STM32_Uma_Camada.PrjPcb) · [Lista completa de materiais](BOM_Engenharia_Uma_Camada.md)

## Estado do arquivo

- O empilhamento foi configurado e salvo no Altium Designer 26.10.1 com **Bottom Layer** como a única camada de sinal. A base retém o contorno de 100 × 80 mm, o substrato FR-4 e cobre nominal de 1 oz. Espessura e tolerâncias devem ser combinadas com quem fabricará a placa.
- A PCB mantém 77 referências, 40 redes elétricas atribuídas, 212 pontos de solda ligados a essas redes no CAD e quatro furos mecânicos. As linhas finas de conexão indicam as ligações a desenhar durante o roteamento.
- Componentes de montagem em superfície ficam na face inferior. Os componentes de terminais passantes ficam na face superior, com solda no cobre inferior. A face superior também pode ter identificação das peças.
- O posicionamento definitivo e o roteamento estão em desenvolvimento. A fabricação depende do DRC e das conferências físicas.

## Caminho de potência e referências de teste

- A fonte de 12 Vcc entra em J1. O positivo passa pelo fusível de 2 A F1, pelo MOSFET Q4 controlado por U5, pelo eFuse U2 e pelo resistor de medição RSH1 antes de chegar ao borne J2. D1 limita surtos na entrada. D4 recebe a corrente indutiva do motor no desligamento.
- O STM32 recebe alimentação por USB. O módulo deve manter LOAD_EN em nível baixo até concluir as verificações. Os limiares de alimentação propostos são 10,8 V para desarme e 11,4 V para rearme, com checagem no nó VIN_FUSED e calibração em bancada. Registre também a queda entre J1 e TP1. [Pinagem e estados](Pinagem_e_Estados.md)
- O shunt de 50 mΩ produz 25 mV a 0,5 A e 75 mV a 1,5 A. O valor inicial do registrador de calibração do INA219 é 8192 para uma escala de corrente de 100 µA por contagem. Use pares de trilhas de medição independentes das trilhas largas do motor. [Datasheet INA219](https://www.ti.com/lit/ds/symlink/ina219.pdf)
- No estágio de entrada, mantenha C8 e C9 próximos a U5. O fabricante especifica capacitância efetiva mínima de 22 nF para C8 e 100 nF para C9 nas condições de uso. [Datasheet LM74700-Q1](https://www.ti.com/lit/ds/symlink/lm74700-q1.pdf)

## Sequência para finalizar

1. Confirmar as dimensões e a ordem dos pinos da Black Pill e do OLED. Verificar a posição dos bornes, o acesso aos cabos e ao fusível F1 e a visibilidade dos LEDs. A montagem pode precisar de espaçadores para dar acesso à parte de baixo.
2. Confirmar a largura e a distância mínimas entre trilhas, os diâmetros de furo e o método de solda do laboratório. Os pads do eFuse U2 têm passo de 0,45 mm. Q4 tem aproximadamente 0,23 mm entre pads adjacentes de gate e source. Esses dois componentes precisam de atenção especial se a PCB for produzida por litografia e montada à mão. [Encapsulamento U2](https://www.ti.com/lit/ds/symlink/tps25947.pdf) · [Encapsulamento Q4](https://www.diodes.com/datasheet/download/DMT6007LFG.pdf)
3. Roteie primeiro a entrada, as proteções, o resistor de medição e a saída para o motor. Mantenha as duas ligações de medição curtas e conectadas diretamente aos terminais de RSH1. Depois faça as ligações de controle, comunicação, alimentação de 3,3 V e terra.
4. Onde duas ligações precisarem cruzar, use um jumper de fio isolado na face superior com os dois pontos soldados na face inferior. Registre cada jumper no esquemático, na PCB e na lista de materiais para que as verificações do Altium incluam essa conexão. A quantidade depende do roteamento.
5. Execute a verificação de regras do Altium após o roteamento. Confira a continuidade elétrica, o retorno do motor, os furos, as aberturas da máscara de solda e a orientação da montagem. Gere o arquivo de cobre inferior, o contorno e a furação da revisão de uma camada. [Pilha de uma camada no Altium](https://www.altium.com/documentation/altium-designer/pcb/defining-layer-stack#defining-a-single-layer-pcb)
6. Meça a corrente do motor durante a partida e em funcionamento. Após a montagem, teste a placa com fonte limitada em corrente e carga de teste antes de conectar o motor. [Conferências físicas e validação de bancada](Validacao_de_Bancada.md)

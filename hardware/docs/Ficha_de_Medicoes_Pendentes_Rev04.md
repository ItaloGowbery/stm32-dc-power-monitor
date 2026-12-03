# Ficha de medições pendentes — eFuse STM32 Rev. 0.4

Use esta ficha quando os módulos e o motor estiverem disponíveis. Fotografias são opcionais; medidas e marcações legíveis são suficientes.

## Ferramentas

- paquímetro com resolução de 0,1 mm ou melhor;
- multímetro;
- fonte de 12 V com limitação de corrente;
- fios adequados ao motor e, se possível, tacômetro;
- papel para marcar a vista adotada: `vista de cima, conector USB para a esquerda`.

## 1. Black Pill STM32F411CEU6

1. Desenergize a placa e remova todos os cabos.
2. Adote a vista de cima, com o USB para a esquerda, e desenhe um retângulo simples.
3. Meça comprimento, largura e altura máxima em milímetros.
4. Meça o passo entre pinos adjacentes e a distância entre os centros das duas fileiras.
5. Conte os pinos de cada fileira.
6. Meça a distância do centro do primeiro pino às duas bordas mais próximas.
7. Registre o texto de cada pino na ordem física, começando no canto superior esquerdo e seguindo no sentido horário.
8. Registre a posição e a saliência do USB, botões, cristal e conector SWD.

Campos: comprimento ___ mm; largura ___ mm; altura ___ mm; passo ___ mm; distância entre fileiras ___ mm; pinos por fileira ___; recuo X/Y do pino 1 ___/___ mm.

## 2. OLED SSD1306

1. Adote a vista da tela, conector para baixo.
2. Meça largura, altura total e espessura máxima.
3. Meça o diâmetro e as coordenadas dos furos a partir do canto inferior esquerdo.
4. Meça o passo do conector e o recuo do primeiro pino às bordas.
5. Copie exatamente a ordem impressa dos pinos, por exemplo `GND, VCC, SCL, SDA`.
6. Confirme se o módulo aceita 3,3 V diretamente.

Campos: largura ___ mm; altura ___ mm; espessura ___ mm; passo ___ mm; ordem dos pinos __________________; furos __________________.

## 3. Módulo INA219, somente se for usado no lugar do CI nu

1. Meça contorno, altura e furação como no OLED.
2. Copie a ordem de todos os pinos e bornes.
3. Leia o valor marcado no shunt da própria placa.
4. Verifique com continuidade quais bornes correspondem a `VIN+` e `VIN-`.
5. Registre os resistores de seleção de endereço e a presença de pull-ups I2C.
6. Não conecte o módulo à PCB principal até comparar seu shunt e sua faixa com a BOM.

Campos: contorno ___ x ___ mm; altura ___ mm; shunt marcado ___; ordem dos pinos __________________; endereço I2C ___; pull-ups ___ kΩ.

## 4. Motor de 12 V

1. Prenda mecanicamente o motor antes de energizar.
2. Ajuste a fonte para 12,0 V e limite inicial de 0,3 A.
3. Aumente o limite gradualmente até o motor partir; registre corrente de partida e duração aproximada.
4. Meça a corrente em vazio após estabilizar por 30 s.
5. Meça a corrente na carga mecânica normal.
6. Para rotor bloqueado, limite o ensaio a menos de 0,5 s e use limite de corrente progressivo; interrompa se houver aquecimento, cheiro ou ruído anormal.
7. Repita cada medida três vezes e anote o maior valor.

Campos: corrente em vazio ___/___/___ A; carga normal ___/___/___ A; partida máxima ___ A por ___ ms; rotor bloqueado máximo ___ A; comprimento dos cabos ___ m; bitola ___ mm².

## 5. Gabinete e ambiente

1. Registre temperatura ambiente mínima e máxima esperada.
2. Informe se o gabinete é aberto, ventilado ou selado.
3. Meça a área disponível para a PCB e a altura livre sobre os dois lados.
4. Marque posições obrigatórias de bornes, USB, botões, LEDs e OLED.
5. Registre vibração, umidade, poeira e proximidade do motor/cabos de potência.
6. Compare a furação do gabinete com a Rev05H. Tomando o canto inferior esquerdo da PCB como origem, os centros ficam em (5, 5), (95, 5), (5, 75) e (95, 75) mm. Confira o diâmetro de 3,2 mm, o espaço para cabeça do parafuso e arruela e a necessidade de furos sem metalização. [Furação exportada](../validation/cam/Rev05H/)

Campos: temperatura ___ a ___ °C; ventilação __________________; área útil ___ x ___ mm; altura superior/inferior ___/___ mm; observações __________________.

## Dados mínimos para fechar a revisão mecânica e elétrica

- tabela completa de pinos da Black Pill;
- dimensões e pinagem do OLED;
- corrente de partida e rotor bloqueado do motor;
- bitola/comprimento dos cabos;
- fabricante e passo dos bornes;
- área e altura disponíveis no gabinete.

Use os dados para comparar o hardware físico com a PCB roteada, atualizar os footprints e o esquema onde houver divergência, aplicar a ECO e repetir o DRC. [Estado atual da placa](Estado_Atual.md)

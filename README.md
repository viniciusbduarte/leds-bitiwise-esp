# Sequência de LEDs com Controle de Direção por Interrupções (ESP32)

Este projeto implementa uma sequência de LEDs com controle de direção utilizando botões e interrupções no ESP32. O sistema permite alternar dinamicamente entre os sentidos da animação (esquerda e direita) com alta responsividade.

---

## Funcionalidade

- Apenas um LED acende por vez, simulando uma "luz que se move".
- A direção da animação é alterada com dois botões conectados aos pinos:
  - **GPIO 34**: Direção para a direita (IR)
  - **GPIO 35**: Direção para a esquerda (VOLTAR)
- Utiliza **interrupções externas** para detectar o pressionamento dos botões de forma eficiente.
- A sequência se move com base em um único bit ativo em um valor de 8 bits, que é deslocado a cada segundo.

---

## Interrupções

O projeto faz uso de interrupções com `gpio_isr_handler_add`, configuradas para detectar bordas de descida (`GPIO_INTR_NEGEDGE`). Cada botão possui sua função de serviço de interrupção (ISR) que altera a variável global `dir`:

```c
static void IRAM_ATTR gpio0_isr_handler(void* arg) {
    uint8_t *v = (uint8_t*) arg;
    *v = 0; // Direção IR (direita)
}

static void IRAM_ATTR gpio1_isr_handler(void* arg) {
    uint8_t *v = (uint8_t*) arg;
    *v = 1; // Direção VOLTAR (esquerda)
}
Isso permite que o sistema reaja imediatamente à mudança de direção.
```

# Operações Bitwise
O valor dos LEDs é determinado com operações de bitwise:

```c
gpio_set_level(leds[i], (valor >> i) & 1);
```
valor >> i desloca o bit para verificar se o LED correspondente deve ser aceso.

valor <<= 1 e valor >>= 1 são usados para mover o bit "aceso" para a esquerda ou para a direita.

O valor circula entre 0b00000001 (LED1) e 0b10000000 (LED8).

Esse uso permite manipulação direta de bits, ideal para sistemas embarcados com eficiência.

## Componentes Utilizados

- 1 × ESP32 DevKit
- 8 × LEDs
- 8 × Resistores de 220Ω
- 2 × Botões (push-button)

## Pinos Utilizados

| Função     | GPIO |
|------------|------|
| LED1        | 5    |
| LED2        | 18   |
| LED3        | 19   |
| LED4        | 21   |
| LED5        | 23   |
| LED6        | 22   |
| LED7        | 15   |
| LED8        | 4    |
| Botão1      | 34   |
| Botão2      | 35   |


## Diagrama do Circuito

![Circuito do Projeto](circuito.png)


## Compilação e Upload

Este projeto utiliza o framework ESP-IDF. 

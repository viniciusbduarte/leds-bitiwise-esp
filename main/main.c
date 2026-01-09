
#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"

// Pinos dos LEDs
#define LED1 GPIO_NUM_5
#define LED2 GPIO_NUM_18
#define LED3 GPIO_NUM_19
#define LED4 GPIO_NUM_21

// Pino do botão
#define BUTTON GPIO_NUM_34

// Variável de 8 bits para armazenar os estados dos LEDs
uint8_t v = 0;

void app_main() {
    // Configura os LEDs como saída
    gpio_config_t io_conf_leds = {
        .pin_bit_mask = (1ULL << LED1) | (1ULL << LED2) | (1ULL << LED3) | (1ULL << LED4),
        .mode = GPIO_MODE_OUTPUT,
        .pull_up_en = 0,
        .pull_down_en = 0,
        .intr_type = GPIO_INTR_DISABLE
    };
    gpio_config(&io_conf_leds);

    // Configura o botão como entrada
    gpio_config_t io_conf_button = {
        .pin_bit_mask = (1ULL << BUTTON),
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = 1,   // usa pull-up interno, botão entre pino e GND
        .pull_down_en = 0,
        .intr_type = GPIO_INTR_DISABLE
    };
    gpio_config(&io_conf_button);

    while (1) {
      
        int botao_pressionado = gpio_get_level(BUTTON) == 0;

        if (botao_pressionado) {
            // Enquanto o botão estiver pressionado, apaga os LEDs
            gpio_set_level(LED1, 0);
            gpio_set_level(LED2, 0);
            gpio_set_level(LED3, 0);
            gpio_set_level(LED4, 0);

            // Incrementa a variável v continuamente
            v++;
            
             if (v > 15) {  // máximo com 2 bits: 00, 01, 10, 11
              v = 0;
      }

            vTaskDelay(pdMS_TO_TICKS(100)); // controle de velocidade de incremento
        } else {
            // Quando o botão for solto, acende os LEDs conforme os bits de v
            gpio_set_level(LED1, (v >> 0) & 1);
            gpio_set_level(LED2, (v >> 1) & 1);
            gpio_set_level(LED3, (v >> 2) & 1);
            gpio_set_level(LED4, (v >> 3) & 1);

          
            vTaskDelay(pdMS_TO_TICKS(100)); // delay normal
        }

        printf("v = %d \n", v, v);
    }
}
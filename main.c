// Código Mariana Pereira
#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "esp_timer.h"
#include "esp_system.h" 


#define LED 2
#define BUZZER 32
#define BOTAO 4

// Função para ligar LED e Buzzer juntos
void sinal(int tempo, int vezes) {
    for (int i = 0; i < vezes; i++) {
        gpio_set_level(LED, 1);
        gpio_set_level(BUZZER, 1);
        vTaskDelay(pdMS_TO_TICKS(tempo));
        
        gpio_set_level(LED, 0);
        gpio_set_level(BUZZER, 0);
        vTaskDelay(pdMS_TO_TICKS(150));
    }
}

void app_main() {
    gpio_set_direction(LED, GPIO_MODE_OUTPUT);
    gpio_set_direction(BUZZER, GPIO_MODE_OUTPUT);
    gpio_set_direction(BOTAO, GPIO_MODE_INPUT);
    gpio_set_pull_mode(BOTAO, GPIO_PULLUP_ONLY);


    while (1) {
        int64_t tempo_botao = 0;

        // ESPERA SEGURAR 5 SeGUNDOS PARA COMEÇAR
        printf("Segure 5s para ligar...\n");
        while (1) {
            if (gpio_get_level(BOTAO) == 0) {
                if (tempo_botao == 0) tempo_botao = esp_timer_get_time();
                if (esp_timer_get_time() - tempo_botao > 5000000) break; 
            } else {
                tempo_botao = 0;
            }
            vTaskDelay(pdMS_TO_TICKS(50));
        }

        // EXECUTA O SOS POR 15 SEGUNDOS E DEPOIS PARA
        printf("SOS Ativado por 15 segundos!\n");
        int64_t inicio_sos = esp_timer_get_time();
        
        
        while ((esp_timer_get_time() - inicio_sos) < 15000000) {
            sinal(150, 3); // S
            sinal(500, 3); // O
            sinal(150, 3); // S
            vTaskDelay(pdMS_TO_TICKS(1000));
        }

        printf("Tempo esgotado. Sistema desligado.\n");
        
    }
}
// Código Mariana Pereira fim :)
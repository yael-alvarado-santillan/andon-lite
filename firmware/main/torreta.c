#include "torreta.h"

#include <stdbool.h>
#include "driver/gpio.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "pines.h"

static const gpio_num_t LED[NUM_ESTADOS] = {
    [ESTADO_ESPERA] = PIN_LED_AMARILLO,
    [ESTADO_NORMAL] = PIN_LED_VERDE,
    [ESTADO_FALLA]  = PIN_LED_ROJO,
    [ESTADO_MANTTO] = PIN_LED_AZUL,
};

static bool s_encendido[NUM_ESTADOS];

static void escribir(int i, bool encendido)
{
    s_encendido[i] = encendido;
    gpio_set_level(LED[i], encendido);
}

esp_err_t torreta_iniciar(void)
{
    uint64_t mascara = 0;
    for (int i = 0; i < NUM_ESTADOS; i++) {
        mascara |= 1ULL << LED[i];
    }
    const gpio_config_t cfg = {
        .pin_bit_mask = mascara,
        .mode = GPIO_MODE_OUTPUT,
    };
    esp_err_t err = gpio_config(&cfg);
    if (err != ESP_OK) {
        return err;
    }
    for (int i = 0; i < NUM_ESTADOS; i++) {
        escribir(i, false);
    }
    return ESP_OK;
}

void torreta_probar(void)
{
    for (int i = 0; i < NUM_ESTADOS; i++) {
        escribir(i, true);
        vTaskDelay(pdMS_TO_TICKS(250));
        escribir(i, false);
    }
}

void torreta_mostrar(estado_t estado)
{
    for (int i = 0; i < NUM_ESTADOS; i++) {
        escribir(i, i == (int)estado);
    }
}

void torreta_alternar(estado_t estado)
{
    escribir(estado, !s_encendido[estado]);
}

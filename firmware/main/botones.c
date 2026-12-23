#include "botones.h"

#include <stdbool.h>
#include "driver/gpio.h"
#include "esp_check.h"
#include "esp_log.h"
#include "freertos/timers.h"

#include "estados.h"
#include "pines.h"

#define DEBOUNCE_MS 30

static const char *TAG = "botones";

typedef struct {
    gpio_num_t    pin;
    evento_t      evento;
    TimerHandle_t timer;
    int           nivel_estable;   // último nivel ya filtrado
} boton_t;

static boton_t s_botones[] = {
    { .pin = PIN_BTN_NORMAL, .evento = EVENTO_BTN_NORMAL },
    { .pin = PIN_BTN_ESPERA, .evento = EVENTO_BTN_ESPERA },
    { .pin = PIN_BTN_FALLA,  .evento = EVENTO_BTN_FALLA  },
    { .pin = PIN_BTN_MANTTO, .evento = EVENTO_BTN_MANTTO },
};
#define NUM_BOTONES (sizeof(s_botones) / sizeof(s_botones[0]))

static QueueHandle_t s_cola;

// 1) Interrupción: corre en cada flanco, rebotes incluidos.
//    Solo reinicia el timer de ese botón. Nada de logs ni esperas aquí.
static void isr_boton(void *arg)
{
    boton_t *b = arg;
    BaseType_t despertar = pdFALSE;
    xTimerResetFromISR(b->timer, &despertar);
    portYIELD_FROM_ISR(despertar);
}

// 2) Timer: solo llega aquí si pasaron DEBOUNCE_MS sin flancos,
//    es decir, cuando el contacto ya dejó de rebotar.
static void cb_debounce(TimerHandle_t timer)
{
    boton_t *b = pvTimerGetTimerID(timer);
    int nivel = gpio_get_level(b->pin);

    if (nivel == b->nivel_estable) {
        return;                    // fue ruido: volvió a donde estaba
    }
    b->nivel_estable = nivel;

    if (nivel == NIVEL_PRESIONADO) {
        // Espera 0: este callback corre en la tarea de timers y no debe bloquearse.
        if (xQueueSend(s_cola, &b->evento, 0) != pdTRUE) {
            ESP_LOGW(TAG, "cola llena, se perdio %s", estados_nombre_evento(b->evento));
        }
    }
}

esp_err_t botones_iniciar(QueueHandle_t cola_eventos)
{
    s_cola = cola_eventos;

    ESP_RETURN_ON_ERROR(gpio_install_isr_service(0), TAG, "servicio de ISR");

    for (size_t i = 0; i < NUM_BOTONES; i++) {
        boton_t *b = &s_botones[i];

        const gpio_config_t cfg = {
            .pin_bit_mask = 1ULL << b->pin,
            .mode = GPIO_MODE_INPUT,
            .pull_up_en = NIVEL_PRESIONADO == 0 ? GPIO_PULLUP_ENABLE : GPIO_PULLUP_DISABLE,
            .pull_down_en = NIVEL_PRESIONADO == 0 ? GPIO_PULLDOWN_DISABLE : GPIO_PULLDOWN_ENABLE,
            .intr_type = GPIO_INTR_ANYEDGE,
        };
        ESP_RETURN_ON_ERROR(gpio_config(&cfg), TAG, "GPIO %d", b->pin);

        b->nivel_estable = !NIVEL_PRESIONADO;

        // Timer de un solo disparo; su ID apunta a este botón.
        b->timer = xTimerCreate("debounce", pdMS_TO_TICKS(DEBOUNCE_MS), pdFALSE, b, cb_debounce);
        ESP_RETURN_ON_FALSE(b->timer, ESP_ERR_NO_MEM, TAG, "sin memoria para el timer");

        // El timer ya existe: ahora sí se puede activar la interrupción.
        ESP_RETURN_ON_ERROR(gpio_isr_handler_add(b->pin, isr_boton, b), TAG, "ISR GPIO %d", b->pin);
    }
    return ESP_OK;
}

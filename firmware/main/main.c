// Andon lite - Fase 1
// Botón -> ISR -> timer de debounce -> cola -> tarea andon -> LEDs y log
#include <inttypes.h>
#include "esp_err.h"
#include "esp_log.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"
#include "freertos/task.h"

#include "botones.h"
#include "estados.h"
#include "torreta.h"

#define LARGO_COLA    10
#define PARPADEO_MS   300
#define STACK_ANDON   4096   // bytes
#define PRIO_ANDON    5

static const char *TAG = "andon";

static void tarea_andon(void *arg)
{
    QueueHandle_t cola = arg;
    estado_t estado = ESTADO_ESPERA;   // tras un apagón no se asume que la máquina opera
    int64_t inicio_us = esp_timer_get_time();

    torreta_probar();
    torreta_mostrar(estado);
    ESP_LOGI(TAG, "Estado inicial: %s", estados_nombre(estado));

    while (true) {
        // En FALLA la espera caduca cada PARPADEO_MS y se invierte el LED.
        // En los demás estados la tarea duerme hasta que llegue un botón.
        TickType_t espera = estado == ESTADO_FALLA ? pdMS_TO_TICKS(PARPADEO_MS) : portMAX_DELAY;

        evento_t evento;
        if (xQueueReceive(cola, &evento, espera) != pdTRUE) {
            torreta_alternar(estado);
            continue;
        }

        estado_t anterior = estado;
        if (!estados_procesar(&estado, evento)) {
            ESP_LOGW(TAG, "%s ignorado en %s", estados_nombre_evento(evento), estados_nombre(estado));
            continue;
        }

        int64_t ahora_us = esp_timer_get_time();
        ESP_LOGI(TAG, "%s -> %s (duro %" PRId64 " s)", estados_nombre(anterior),
                 estados_nombre(estado), (ahora_us - inicio_us) / 1000000);
        inicio_us = ahora_us;
        torreta_mostrar(estado);
    }
}

void app_main(void)
{
    ESP_LOGI(TAG, "Andon lite - Fase 1");

    QueueHandle_t cola = xQueueCreate(LARGO_COLA, sizeof(evento_t));
    ESP_ERROR_CHECK(cola ? ESP_OK : ESP_ERR_NO_MEM);

    ESP_ERROR_CHECK(torreta_iniciar());
    ESP_ERROR_CHECK(botones_iniciar(cola));

    BaseType_t ok = xTaskCreate(tarea_andon, "andon", STACK_ANDON, cola, PRIO_ANDON, NULL);
    ESP_ERROR_CHECK(ok == pdPASS ? ESP_OK : ESP_ERR_NO_MEM);
    // app_main termina aquí; las tareas de FreeRTOS siguen corriendo.
}

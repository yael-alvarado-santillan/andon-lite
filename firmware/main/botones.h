// Botones con interrupción + debounce. Cada pulsación manda un evento_t a la cola.
#pragma once
#include "esp_err.h"
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"

// La cola debe ser de elementos evento_t.
esp_err_t botones_iniciar(QueueHandle_t cola_eventos);

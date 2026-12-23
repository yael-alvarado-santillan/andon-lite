// LEDs de la torreta. Solo la llama la tarea andon.
#pragma once
#include "esp_err.h"
#include "estados.h"

esp_err_t torreta_iniciar(void);
void torreta_probar(void);              // enciende cada LED un momento (bloquea ~1 s)
void torreta_mostrar(estado_t estado);  // enciende solo el LED de ese estado
void torreta_alternar(estado_t estado); // invierte ese LED (para parpadear)

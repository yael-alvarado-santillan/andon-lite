// Máquina de estados. No conoce GPIOs ni FreeRTOS: solo decide.
#pragma once
#include <stdbool.h>

typedef enum {
    ESTADO_ESPERA = 0,
    ESTADO_NORMAL,
    ESTADO_FALLA,
    ESTADO_MANTTO,
    NUM_ESTADOS
} estado_t;

typedef enum {
    EVENTO_BTN_NORMAL = 0,
    EVENTO_BTN_ESPERA,
    EVENTO_BTN_FALLA,
    EVENTO_BTN_MANTTO,
    NUM_EVENTOS
} evento_t;

// Devuelve true si hubo cambio de estado; en ese caso actualiza *estado.
bool estados_procesar(estado_t *estado, evento_t evento);

const char *estados_nombre(estado_t estado);
const char *estados_nombre_evento(evento_t evento);

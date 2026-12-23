#include "estados.h"

// Fila = estado actual, columna = evento, celda = estado siguiente.
// Si la celda repite el estado actual, el evento se ignora.
// Regla clave: de FALLA solo se sale pasando por MANTENIMIENTO.
static const estado_t TRANSICIONES[NUM_ESTADOS][NUM_EVENTOS] = {
    //                  BTN_NORMAL     BTN_ESPERA     BTN_FALLA     BTN_MANTTO
    [ESTADO_ESPERA] = { ESTADO_NORMAL, ESTADO_ESPERA, ESTADO_FALLA, ESTADO_MANTTO },
    [ESTADO_NORMAL] = { ESTADO_NORMAL, ESTADO_ESPERA, ESTADO_FALLA, ESTADO_MANTTO },
    [ESTADO_FALLA]  = { ESTADO_FALLA,  ESTADO_FALLA,  ESTADO_FALLA, ESTADO_MANTTO },
    [ESTADO_MANTTO] = { ESTADO_NORMAL, ESTADO_ESPERA, ESTADO_FALLA, ESTADO_MANTTO },
};

bool estados_procesar(estado_t *estado, evento_t evento)
{
    if (*estado >= NUM_ESTADOS || evento >= NUM_EVENTOS) {
        return false;
    }
    estado_t siguiente = TRANSICIONES[*estado][evento];
    if (siguiente == *estado) {
        return false;
    }
    *estado = siguiente;
    return true;
}

const char *estados_nombre(estado_t estado)
{
    static const char *const NOMBRES[NUM_ESTADOS] = {
        [ESTADO_ESPERA] = "ESPERA",
        [ESTADO_NORMAL] = "NORMAL",
        [ESTADO_FALLA]  = "FALLA",
        [ESTADO_MANTTO] = "MANTENIMIENTO",
    };
    return estado < NUM_ESTADOS ? NOMBRES[estado] : "?";
}

const char *estados_nombre_evento(evento_t evento)
{
    static const char *const NOMBRES[NUM_EVENTOS] = {
        [EVENTO_BTN_NORMAL] = "BTN_NORMAL",
        [EVENTO_BTN_ESPERA] = "BTN_ESPERA",
        [EVENTO_BTN_FALLA]  = "BTN_FALLA",
        [EVENTO_BTN_MANTTO] = "BTN_MANTTO",
    };
    return evento < NUM_EVENTOS ? NOMBRES[evento] : "?";
}

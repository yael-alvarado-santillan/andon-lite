// Prueba la máquina de estados en la computadora, sin ESP32:
//   cc -I../main test_estados.c ../main/estados.c -o /tmp/test_estados && /tmp/test_estados
#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include "estados.h"

static void probar(estado_t desde, evento_t ev, estado_t esperado)
{
    estado_t e = desde;
    bool cambio = estados_procesar(&e, ev);
    assert(e == esperado);
    assert(cambio == (desde != esperado));
}

int main(void)
{
    const evento_t eventos[] = { EVENTO_BTN_NORMAL, EVENTO_BTN_ESPERA, EVENTO_BTN_FALLA, EVENTO_BTN_MANTTO };
    const estado_t destino[] = { ESTADO_NORMAL, ESTADO_ESPERA, ESTADO_FALLA, ESTADO_MANTTO };

    // Desde ESPERA, NORMAL y MANTENIMIENTO cada botón lleva a su estado.
    const estado_t libres[] = { ESTADO_ESPERA, ESTADO_NORMAL, ESTADO_MANTTO };
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 4; j++) {
            probar(libres[i], eventos[j], destino[j]);
        }
    }
    // Desde FALLA solo se sale a MANTENIMIENTO.
    probar(ESTADO_FALLA, EVENTO_BTN_NORMAL, ESTADO_FALLA);
    probar(ESTADO_FALLA, EVENTO_BTN_ESPERA, ESTADO_FALLA);
    probar(ESTADO_FALLA, EVENTO_BTN_FALLA,  ESTADO_FALLA);
    probar(ESTADO_FALLA, EVENTO_BTN_MANTTO, ESTADO_MANTTO);

    puts("16 transiciones OK");
    return 0;
}

# Andon lite

Sistema de señalización de estado de máquina (*Andon*) con ESP32, escrito en C con **ESP-IDF** y **FreeRTOS**.

*Machine-status signaling system (Andon) built on ESP32 with ESP-IDF and FreeRTOS: interrupt-driven debounced buttons, an event queue and a table-driven state machine.*

![Demostración: falla, mantenimiento, espera y normal](docs/demo.gif)

Un Andon muestra de un vistazo si una máquina opera, está en espera, tiene una falla o está en mantenimiento. Este proyecto es una versión propia y genérica, hecha desde cero para aprender y practicar firmware embebido.

## Qué hace

- Lee cuatro botones por **interrupción**, con debounce de 30 ms.
- Envía cada pulsación por una **cola de FreeRTOS**.
- Decide con una **máquina de estados** basada en una tabla.
- Muestra el estado con LEDs; la falla **parpadea sin bloquear** el sistema.
- Registra por **UART** cada cambio, su duración y los eventos ignorados.

## Estados

| Estado | LED | Se activa con |
|---|---|---|
| Espera (inicial) | Amarillo fijo | Botón Espera |
| Normal | Verde fijo | Botón Normal |
| Falla | Rojo parpadeando | Botón Falla |
| Mantenimiento | Azul fijo | Botón Mantenimiento |

```mermaid
stateDiagram-v2
    [*] --> ESPERA
    ESPERA --> NORMAL
    ESPERA --> FALLA
    ESPERA --> MANTENIMIENTO
    NORMAL --> ESPERA
    NORMAL --> FALLA
    NORMAL --> MANTENIMIENTO
    FALLA --> MANTENIMIENTO
    MANTENIMIENTO --> NORMAL
    MANTENIMIENTO --> ESPERA
    MANTENIMIENTO --> FALLA
```

- **De FALLA solo se sale por MANTENIMIENTO**, para que una falla no se borre sin atenderla.
- **Arranca en ESPERA**: tras un corte de luz no se asume que la máquina está operando.

## Cómo funciona

```mermaid
flowchart LR
    B[Botón] --> I[Interrupción]
    I --> T[Timer de 30 ms]
    T --> Q[Cola de eventos]
    Q --> A[Tarea andon]
    A --> L[LEDs]
    A --> U[Log UART]
```

| Archivo | Responsabilidad |
|---|---|
| `main.c` | Crea la cola y la tarea principal |
| `botones.c` | Interrupciones y debounce |
| `estados.c` | Tabla de transiciones, sin depender del hardware |
| `torreta.c` | Control de los LEDs |
| `pines.h` | Asignación de pines |

**Decisiones de diseño**

- La interrupción solo reinicia un timer. El pin se lee cuando pasan 30 ms sin rebotes.
- Una sola tarea controla los LEDs. En falla espera eventos máximo 300 ms; si no llega ninguno, invierte el LED. Así no hace falta otro timer ni proteger datos compartidos.
- La máquina de estados no usa GPIO ni FreeRTOS, por lo que se puede probar en la computadora.

## Materiales

| Cantidad | Componente |
|---|---|
| 1 | ESP32 DevKit V1 (30 pines) |
| 4 | Botón pulsador de 4 patas |
| 4 | LED: verde, amarillo, rojo y azul |
| 4 | Resistencia de 220 Ω |
| 1 | Protoboard |
| — | Cables y cable micro USB de datos |

## Conexiones

![Diagrama de conexiones](docs/conexiones.svg)

| Función | Botón | LED |
|---|---|---|
| Normal | GPIO 26 | GPIO 27 (verde) |
| Espera | GPIO 25 | GPIO 14 (amarillo) |
| Falla | GPIO 33 | GPIO 13 (rojo) |
| Mantenimiento | GPIO 32 | GPIO 12 (azul) |

Los botones usan el pull-up interno y conectan a GND al presionarse.

> **GPIO 12** define el voltaje de la memoria flash al arrancar y debe estar en 0. Su LED debe ir hacia GND, no hacia 3.3 V.

<img src="docs/protoboard.jpg" alt="Prototipo en protoboard" width="380">

## Compilar y cargar

Requiere [ESP-IDF v6.0.2](https://docs.espressif.com/projects/esp-idf/en/v6.0.2/esp32/get-started/index.html).

```bash
git clone https://github.com/yael-alvarado-santillan/andon-lite.git
cd andon-lite/firmware
idf.py set-target esp32
idf.py build
idf.py -p PUERTO flash monitor
```

Cambia `PUERTO` por el de tu placa (en macOS, `ls /dev/cu.*`). Para salir del monitor: `Ctrl + ]`.

## Pruebas

**En la placa.** Fragmento del log real:

```
I (1260) andon: Estado inicial: ESPERA
I (8030) andon: ESPERA -> MANTENIMIENTO (duro 7 s)
I (12070) andon: MANTENIMIENTO -> FALLA (duro 4 s)
W (16920) andon: BTN_ESPERA ignorado en FALLA
W (21570) andon: BTN_NORMAL ignorado en FALLA
W (24200) andon: BTN_FALLA ignorado en FALLA
I (26920) andon: FALLA -> MANTENIMIENTO (duro 14 s)
```

**En la computadora**, las 16 transiciones, sin ESP32:

```bash
cd firmware/test_host
cc -I../main test_estados.c ../main/estados.c -o /tmp/test_estados && /tmp/test_estados
```

## Próximas versiones

- [x] **v0.1.0** Botones, máquina de estados, LEDs y logs (prototipo en protoboard)
- [ ] **v0.2.0** Pantalla LCD, reloj RTC y registro en microSD
- [ ] **v0.3.0** WiFi y envío de eventos a una base de datos
- [ ] **v1.0.0** Página web con estado actual e historial: sistema completo
- [ ] **v2.0.0** Interfaz touch con Raspberry Pi

## Autor

[Yael Alvarado Santillán](https://github.com/yael-alvarado-santillan)

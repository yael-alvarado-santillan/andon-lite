// Todo lo que depende del cableado vive aquí.
#pragma once
#include "driver/gpio.h"

// Botones: un lado al GPIO, el otro a GND (usan el pull-up interno).
#define PIN_BTN_NORMAL   GPIO_NUM_26
#define PIN_BTN_ESPERA   GPIO_NUM_25
#define PIN_BTN_FALLA    GPIO_NUM_33
#define PIN_BTN_MANTTO   GPIO_NUM_32

// Con pull-up y botón a GND, presionado se lee 0.
#define NIVEL_PRESIONADO 0

// LEDs: GPIO -> resistencia -> LED -> GND (encienden con 1).
#define PIN_LED_VERDE    GPIO_NUM_27
#define PIN_LED_AMARILLO GPIO_NUM_14
#define PIN_LED_ROJO     GPIO_NUM_13
#define PIN_LED_AZUL     GPIO_NUM_12   // pin de arranque: debe estar en 0 al encender

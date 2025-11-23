#include "tm4c1294ncpdt.h"
#include <stdint.h>

// Definiciones de máscaras de bits para los pines 0 y 1.
#define PN0 (1U << 0)
#define PN1 (1U << 1)

// Prototipo de función: Se declara tipo 'void' (no retorna valor) y recibe un parámetro 'int' (tiempo).
void delay(int time);

int main() {

    // Habilitando el Clock Gating en el puerto N (Bit 12).
    SYSCTL_RCGCGPIO_R = (1U << 12);

    // Configurando PN0 y PN1 como salidas.
    GPIO_PORTN_DIR_R = (PN1 | PN0);

    // Habilitando PN0 y PN1 para función digital.
    GPIO_PORTN_DEN_R = (PN1 | PN0);

    // Bucle while principal.
    while(1) {

        // Encendiendo PN1 y apagando PN0 (preservando el resto del puerto).
        GPIO_PORTN_DATA_R = (GPIO_PORTN_DATA_R & ~PN0) | PN1;
        delay(500000);

        // Encendiendo PN0 y apagando PN1 (preservando el resto del puerto).
        GPIO_PORTN_DATA_R = (GPIO_PORTN_DATA_R & ~PN1) | PN0;
        delay(500000);

    }

}

// Definición de la función delay.
void delay(int time) {

    int volatile delay;
    delay = 0;

    // Rutina de retardo que usa el parámetro 'time' como límite.
    while(delay < time) {
        ++delay;
    }

}

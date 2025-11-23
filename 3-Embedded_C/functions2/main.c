#include <stdint.h>
#include "tm4c1294ncpdt.h"
#include "delay.h" // Inclusión de librería propia para retardos.

// Definiciones de máscaras de bits para los pines del Puerto N.
#define PN0 (1U << 0)
#define PN1 (1U << 1)

// Definiciones de máscaras de bits para los pines del Puerto F.
#define PF0 (1U << 0)
#define PF4 (1U << 4)

int main() {

    // Habilitando el Clock Gating para el Puerto N (Bit 12) y Puerto F (Bit 5).
    SYSCTL_RCGCGPIO_R = ((1U << 12) | (1U << 5));

    // Configurando PN0 y PN1 como salidas.
    GPIO_PORTN_DIR_R = (PN1 | PN0);
    // Habilitando PN0 y PN1 para función digital.
    GPIO_PORTN_DEN_R = (PN1 | PN0);

    // Configurando PF0 y PF4 como salidas.
    GPIO_PORTF_DIR_R = (PF4 | PF0);
    // Habilitando PF0 y PF4 para función digital.
    GPIO_PORTF_DEN_R = (PF4 | PF0);

    // Bucle while principal.
    while(1) {

        // Encendiendo PN1 y apagando PN0.
        GPIO_PORTN_DATA_R = (GPIO_PORTN_DATA_R & ~PN0) | PN1;
        delay(250000);

        // Encendiendo PN0 y apagando PN1.
        GPIO_PORTN_DATA_R = (GPIO_PORTN_DATA_R & ~PN1) | PN0;
        delay(250000);

        // Apagando ambos pines del Puerto N (La operación AND entre 1 y 2 resulta en 0).
        GPIO_PORTN_DATA_R = PN1 & PN0;

        // Encendiendo PF4 y apagando PF0.
        GPIO_PORTF_DATA_R = (GPIO_PORTF_DATA_R & ~PF0) | PF4;
        delay(250000);

        // Encendiendo PF0 y apagando PF4.
        GPIO_PORTF_DATA_R = (GPIO_PORTF_DATA_R & ~PF4) | PF0;
        delay(250000);

        // Apagando ambos pines del Puerto F (La operación AND entre bits distintos resulta en 0).
        GPIO_PORTF_DATA_R = PF4 & PF0;

    }

}

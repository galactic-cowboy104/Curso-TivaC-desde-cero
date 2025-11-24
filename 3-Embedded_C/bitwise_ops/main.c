#include "tm4c1294ncpdt.h"
#include <stdint.h>

// Definiciones de máscaras de bits.
#define PN0 (1U << 0)
#define PN1 (1U << 1)

int main() {

    // Variable 'volatile' para evitar optimización del compilador.
    int volatile delay;

    // Habilitando el Clock Gating en el puerto N (Bit 12).
    SYSCTL_RCGCGPIO_R = (1U << 12);

    // Configurando PN0 y PN1 como salidas.
    GPIO_PORTN_DIR_R = (PN1 | PN0);

    // Habilitando PN0 y PN1 para función digital.
    GPIO_PORTN_DEN_R = (PN1 | PN0);

    // Bucle while principal.
    while(1) {

        delay = 0;
        while(delay < 1000000) {
            // Bitwise: Apaga PN0 (AND-NOT) y enciende PN1 (OR) sin alterar el resto del puerto.
            GPIO_PORTN_DATA_R = (GPIO_PORTN_DATA_R & ~PN0) | PN1;
            ++delay;
        }

        delay = 0;
        while(delay < 1000000) {
            // Bitwise: Apaga PN1 (AND-NOT) y enciende PN0 (OR) preservando otros bits.
            GPIO_PORTN_DATA_R = (GPIO_PORTN_DATA_R & ~PN1) | PN0;
            ++delay;
        }

    }

}

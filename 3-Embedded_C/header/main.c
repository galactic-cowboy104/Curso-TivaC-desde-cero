#include "tm4c1294ncpdt.h" // Archivo de cabecera con las definiciones de los registros.
#include <stdint.h>

int main() {

    // Variable 'volatile' para el contador de retardo.
    int volatile delay;

    // Habilitando el Clock Gating en el puerto N.
    SYSCTL_RCGCGPIO_R = 0x1000U;

    // Configurando PN_1 como salida.
    GPIO_PORTN_DIR_R = 0x02U;

    // Habilitando PN_1 para función digital.
    GPIO_PORTN_DEN_R = 0x02U;

    // Bucle while principal.
    while(1) {

        // Ejecutando primera rutina con retraso de 1000000 ciclos
        delay = 0;
        while(delay < 1000000) {
            // Prendiendo el LED conectado a PN_1.
            GPIO_PORTN_DATA_R = 0x02U;
            ++delay;
        }

        // Ejecutando segunda rutina con retraso de 1000000 ciclos
        delay = 0;
        while(delay < 1000000) {
            // Apagando el LED conectado a PN_1.
            GPIO_PORTN_DATA_R = 0x00U;
            ++delay;
        }

    }

}

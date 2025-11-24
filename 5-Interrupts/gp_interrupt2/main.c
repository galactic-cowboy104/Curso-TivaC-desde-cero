#include "tm4c1294ncpdt.h"
#include <stdint.h>

void delayMiliseconds(int delay);

int main(void) {

    // Habilitar reloj para Puerto N (LEDs) y Puerto J (Botones).
    SYSCTL_RCGCGPIO_R |= ((1U << 12) | (1U << 8));
    
    // Configurar PN0 y PN1 como salidas.
    GPIO_PORTN_DIR_R |= 0x03;
    GPIO_PORTN_DEN_R |= 0x03;

    // Configurar PJ0 y PJ1 como entradas.
    GPIO_PORTJ_DIR_R &= ~0x03;
    GPIO_PORTJ_DEN_R |= 0x03;
    // Habilitar Pull-Up para PJ0 y PJ1 (Lógica negativa).
    GPIO_PORTJ_PUR_R |= 0x03;

    // Deshabilitar interrupciones globales antes de configurar.
    __asm("    cpsid   i\n");

    // Configuración de disparo: Por flancos (IS=0), Un solo flanco (IBE=0), Flanco de bajada (IEV=0).
    GPIO_PORTJ_IS_R &= ~0x03;
    GPIO_PORTJ_IBE_R &= ~0x03;
    GPIO_PORTJ_IEV_R &= ~0x03;
    
    // Limpiar banderas previas.
    GPIO_PORTJ_ICR_R |= 0x03;
    
    // Armar interrupción (Unmask) para PJ0 y PJ1.
    GPIO_PORTJ_IM_R |= 0x03;

    // Configurar prioridad y habilitar IRQ 51 (Puerto J) en el NVIC.
    NVIC_PRI12_R |= NVIC_PRI12_INT51_M;
    NVIC_EN1_R = (1U << 19);

    // Habilitar interrupciones globales.
    __asm("    cpsie   i\n");

    // Bucle principal vacío. El procesador no hace nada hasta que ocurre el evento.
    while (1) {
    }

}

// Manejador de interrupción (ISR - Interrupt Service Routine)
void GPIOJHandler(void) {

    // Bucle de verificación: Revisa el registro de Estado Enmascarado (MIS).
    while (GPIO_PORTJ_MIS_R != 0x00) {

        // Identificación de la fuente PJ0
        if (GPIO_PORTJ_MIS_R & 0x01) {

            int i;
            // Acción para PJ0: Parpadeo de PN1 (0x02).
            for (i = 0; i < 3; i ++) {
                GPIO_PORTN_DATA_R |= 0x02;
                delayMiliseconds(100);
                GPIO_PORTN_DATA_R &= ~0x02;
                delayMiliseconds(100);
            }

            // Limpiar la bandera de interrupción.
            GPIO_PORTJ_ICR_R |= 0x03;

        // Identificación de la fuente PJ1
        } else if (GPIO_PORTJ_MIS_R & 0x02) {

            int i;
            // Acción para PJ1: Parpadeo de PN0 (0x01).
            for (i = 0; i < 3; i ++) {
                GPIO_PORTN_DATA_R |= 0x01;
                delayMiliseconds(100);
                GPIO_PORTN_DATA_R &= ~0x01;
                delayMiliseconds(100);
            }

            // Limpiar la bandera de interrupción.
            GPIO_PORTJ_ICR_R |= 0x03;

        }

    }

}

void delayMiliseconds(int delay) {

    int i;
    for (i = 0; i < delay; i ++) {
        int j;
        for(j = 0; j < 3180; j ++) {
        }
    }

}

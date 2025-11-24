#include "tm4c1294ncpdt.h"
#include <stdint.h>

void delayMiliseconds(int delay);

int main(void) {

    // Habilitar reloj para Puerto N (LEDs) y Puerto J (Botones de usuario).
    SYSCTL_RCGCGPIO_R |= ((1U << 12) | (1U << 8));
    
    // Configurar PN0 y PN1 como salidas digitales.
    GPIO_PORTN_DIR_R |= 0x03;
    GPIO_PORTN_DEN_R |= 0x03;

    // Configurar PJ0 y PJ1 como entradas digitales.
    GPIO_PORTJ_DIR_R &= ~0x03;
    GPIO_PORTJ_DEN_R |= 0x03;
    
    // Habilitar resistencias de Pull-Up (PUR) para los botones (lógica negativa).
    GPIO_PORTJ_PUR_R |= 0x03;

    // Deshabilitar interrupciones globales (Safety First) antes de configurar.
    __asm("    cpsid   i\n"); 

    // Configuración de interrupción en pines del Puerto J:
    // IS=0 (Por flanco), IBE=0 (No ambos flancos), IEV=0 (Flanco de bajada/Falling Edge).
    GPIO_PORTJ_IS_R &= ~0x03;
    GPIO_PORTJ_IBE_R &= ~0x03;
    GPIO_PORTJ_IEV_R &= ~0x03;
    
    // Limpiar cualquier bandera pendiente antes de habilitar.
    GPIO_PORTJ_ICR_R |= 0x03;
    
    // IM (Interrupt Mask): "Armar" la interrupción para PJ0 y PJ1.
    GPIO_PORTJ_IM_R |= 0x03;

    // Establecer prioridad para la Interrupción 51 (Puerto J).
    NVIC_PRI12_R |= NVIC_PRI12_INT51_M;
    
    // Habilitar la Interrupción 51 en el NVIC.
    // IRQ 51 cae en el registro EN1 (32-63). Bit = 51 - 32 = 19.
    NVIC_EN1_R = (1 << 19);

    // Habilitar interrupciones globales (El sistema ya puede escuchar).
    __asm("    cpsie   i\n"); 

    while (1) {
        // El CPU pasa aquí todo el tiempo hasta que ocurre el evento.
        GPIO_PORTN_DATA_R |= 0x02;
        delayMiliseconds(100);
        GPIO_PORTN_DATA_R &= ~0x02;
        delayMiliseconds(100);
    }

}

// Manejador de interrupción (ISR - Interrupt Service Routine)
void GPIOJHandler(void) {

    int i;
    // Respuesta al evento: Parpadeo rápido en PN0 tres veces.
    for (i = 0; i < 3; i ++) {
        GPIO_PORTN_DATA_R |= 0x01;
        delayMiliseconds(50);
        GPIO_PORTN_DATA_R &= ~0x01;
        delayMiliseconds(50);
    }

    // Escribir 1 en ICR avisa al controlador que la solicitud fue atendida.
    GPIO_PORTJ_ICR_R |= 0x03;

}

void delayMiliseconds(int delay) {

    int i;
    for (i = 0; i < delay; i ++) {
        int j;
        for(j = 0; j < 3180; j ++) {
        }
    }

}

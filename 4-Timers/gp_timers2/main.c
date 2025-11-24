#include "tm4c1294ncpdt.h"
#include <stdint.h>

// Prototipo: Función para generar retardo usando el Timer en modo periódico.
void periodic_timer(uint32_t mdelay);

int main () {

    volatile uint32_t dummy_read;

    // Habilitando el Clock Gating en el puerto N (Bit 12).
    SYSCTL_RCGCGPIO_R |= (1U << 12);
    
    // Lecturas dummy de estabilización.
    dummy_read = SYSCTL_RCGCGPIO_R;
    dummy_read = SYSCTL_RCGCGPIO_R;

    // Configurando PN1 como salida digital.
    GPIO_PORTN_DIR_R |= 0x02;
    GPIO_PORTN_DEN_R |= 0x02;

    while(1) {
        // Bitwise: Operación XOR para conmutar el estado del LED.
        GPIO_PORTN_DATA_R ^= 0x02;
        periodic_timer(500);
    }

}

void periodic_timer(uint32_t mdelay) {

    volatile uint32_t dummy_read;

    // Habilitar reloj para el Timer 0.
    SYSCTL_RCGCTIMER_R |= (1U << 0);
    dummy_read = SYSCTL_RCGCTIMER_R;
    dummy_read = SYSCTL_RCGCTIMER_R;

    // Deshabilitar Timer 0A antes de configurar.
    TIMER0_CTL_R &= ~0x01;

    // Configurar modo de 32-bit.
    TIMER0_CFG_R = 0x00;

    // Configurar modo Periódico (Bit TAMR = 0x2).
    TIMER0_TAMR_R |= 0x02;

    // Cargar valor para 1 milisegundo exacto (Base de tiempo).
    TIMER0_TAILR_R = 16000 - 1;

    // Limpiar bandera de finalización previa.
    TIMER0_ICR_R = 0x01;

    // Habilitar Timer 0A.
    TIMER0_CTL_R |= 0x01;

    int j;
    // Bucle para repetir el ciclo de 1ms tantas veces como indique 'mdelay'.
    for(j = 0; j < mdelay; j ++) {
        
        // Polling: Esperar a que la bandera de Timeout (RIS) se levante (pasa cada 1ms).
        while((TIMER0_RIS_R & 0x01) == 0);
        
        // Importante: Limpiar la bandera manualmente para esperar el siguiente ciclo.
        TIMER0_ICR_R = 0x01;
    }

}

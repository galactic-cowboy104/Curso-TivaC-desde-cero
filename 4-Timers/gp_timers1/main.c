#include "tm4c1294ncpdt.h"
#include <stdint.h>

// Prototipo: Función 'void' que recibe un entero de 32 bits (milisegundos) para generar retardo.
void oneshot_timer(uint32_t mdelay);

int main () {

    volatile uint32_t dummy_read;

    // Habilitando el Clock Gating en el puerto N (Bit 12).
    SYSCTL_RCGCGPIO_R |= (1U << 12);
    
    // Lecturas dummy para asegurar que el bus del periférico esté estable antes de usarlo.
    dummy_read = SYSCTL_RCGCGPIO_R;
    dummy_read = SYSCTL_RCGCGPIO_R;

    // Configurando PN1 como salida digital.
    GPIO_PORTN_DIR_R |= 0x02;
    GPIO_PORTN_DEN_R |= 0x02;

    while(1) {
        // Bitwise: Operación XOR (^=) para conmutar (toggle) el estado del LED en PN1.
        GPIO_PORTN_DATA_R ^= 0x02;
        oneshot_timer(100);
    }

}

void oneshot_timer(uint32_t mdelay) {
    
    volatile uint32_t dummy_read;

    // Habilitar reloj para el Timer 0.
    SYSCTL_RCGCTIMER_R |= (1U << 0);
    // Lecturas dummy de estabilización.
    dummy_read = SYSCTL_RCGCTIMER_R;
    dummy_read = SYSCTL_RCGCTIMER_R;

    // Deshabilitar Timer 0A antes de configurar (Bit TAEN = 0).
    TIMER0_CTL_R &= ~0x01;

    // Configurar modo de 32-bit (concatenado).
    TIMER0_CFG_R = 0x00;

    // Configurar modo One-Shot (Bit TAMR = 0x1).
    TIMER0_TAMR_R |= 0x01;

    // Cargar valor de cuenta regresiva.
    TIMER0_TAILR_R = (16000 * mdelay) - 1;

    // Limpiar la bandera de finalización de conteo (TATORIS) escribiendo en ICR.
    TIMER0_ICR_R = 0x01;

    // Habilitar Timer 0A (Bit TAEN = 1).
    TIMER0_CTL_R |= 0x01;

    // Polling: Esperar hasta que la bandera de estado (RIS) indique Timeout.
    while((TIMER0_RIS_R & 0x01) == 0) {

    }

}

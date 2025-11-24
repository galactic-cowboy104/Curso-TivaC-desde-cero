#include "tm4c1294ncpdt.h"
#include <stdint.h>

// Prototipo: Inicializa el Timer 4A para operar en modo de captura de eventos (Edge-Count).
void timer4A_RisingEdgeEvent_init(void);

// Prototipo: Lee y retorna el valor actual del registro de conteo del Timer.
int timer4A_RisingEdgeEvent_capture(void);

// Variable global para almacenar el acumulado de flancos ascendentes detectados por el hardware.
uint32_t number_of_events = 0;

int main() {

    timer4A_RisingEdgeEvent_init();

    while(1) {
        // Lee el registro TAR (Timer A Register) para ver cuántos eventos ha contado.
        number_of_events = timer4A_RisingEdgeEvent_capture();
    }

}

void timer4A_RisingEdgeEvent_init(void) {

    volatile uint32_t dummy_read;
    
    // Habilitar reloj para el Timer 4 (Bit 4).
    SYSCTL_RCGCTIMER_R |= (1U << 4);
    // Habilitar reloj para el Puerto M (Bit 11).
    SYSCTL_RCGCGPIO_R |= (1U << 11);
    
    dummy_read = SYSCTL_RCGCTIMER_R;
    dummy_read = SYSCTL_RCGCGPIO_R;

    // Configurar PM4 como entrada (Bit 4 = 0).
    GPIO_PORTM_DIR_R &= ~0x10;
    // Habilitar función digital en PM4.
    GPIO_PORTM_DEN_R |= 0x10;
    // Habilitar función alternativa (AFSEL) para PM4 (Hardware control).
    GPIO_PORTM_AFSEL_R |= 0x10;
    
    // Configurar PM4 para conectarse al Timer 4 (Valor 3 en el nibble 4).
    // Limpia el campo PCM4.
    GPIO_PORTM_PCTL_R &= ~0x000F0000;
    // Escribe 3 (T4CCP0) en el campo PCM4.
    GPIO_PORTM_PCTL_R |= 0x00030000;

    // Deshabilitar Timer 4A antes de configurar.
    TIMER4_CTL_R &= ~0x01;
    
    // Configurar modo dividido de 16 bits (Split Mode).
    TIMER4_CFG_R = 0x04;
    
    // Configurar modo de Captura (Bit 1:0 = 3) y Conteo Ascendente (Bit 4 = 1).
    TIMER4_TAMR_R |= 0x13;
    
    // Establecer el límite de conteo (Valor de coincidencia).
    TIMER4_TAMATCHR_R |= 0xFFFF;
    // Establecer prescaler para extender el rango (si fuera necesario).
    TIMER4_TAPMR_R |= 0xFF;
    
    // Habilitar Timer 4A.
    TIMER4_CTL_R |= 0x01;

}

int timer4A_RisingEdgeEvent_capture(void) {
    // Retorna el valor actual del contador (Cuenta los flancos recibidos).
    return TIMER4_TAR_R;
}

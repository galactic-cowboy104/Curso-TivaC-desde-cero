#include "tm4c1294ncpdt.h"
#include <stdint.h>

int main(void) {

    // Habilitando el Clock Gating en el puerto N (Bit 12).
    SYSCTL_RCGCGPIO_R |= (1U << 12);
    
    // Configurando PN1 como salida digital.
    GPIO_PORTN_DIR_R |= 0x02;
    GPIO_PORTN_DEN_R |= 0x02;

    // Configurar SysTick: Cargar valor de recarga para 1 segundo.
    // Fórmula: (Frecuencia_Reloj * Retardo) - 1. Asumiendo 16 MHz.
    NVIC_ST_RELOAD_R = 16000000 - 1;

    // Configurar Control del SysTick:
    // Bit 0 (ENABLE) = 1: Habilita el contador.
    // Bit 2 (CLK_SRC) = 1: Usa el reloj del sistema (System Clock).
    NVIC_ST_CTRL_R = 0x05;

    while(1) {
        // Polling: Leer el Bit 16 (COUNT FLAG) del registro de control.
        // Este bit se pone en 1 automáticamente cuando el contador llega a 0.
        if(NVIC_ST_CTRL_R & 0x10000) {
            // Bitwise: Operación XOR para conmutar (toggle) el estado del LED en PN1.
            GPIO_PORTN_DATA_R ^= 0x02;
        } 
    }

}

#include "tm4c1294ncpdt.h"
#include <stdint.h>

int main(void) {

    // Habilitar reloj para el Puerto N (LED).
    SYSCTL_RCGCGPIO_R |= (1U << 12);
    
    // Configurar PN1 como salida digital.
    GPIO_PORTN_DIR_R |= 0x02;
    GPIO_PORTN_DEN_R |= 0x02;

    // Deshabilitar interrupciones globales antes de tocar el NVIC.
    __asm("    cpsid   i\n"); 

    // Cargar valor para 1 segundo (16,000,000 ciclos - 1).
    NVIC_ST_RELOAD_R = 16000000 - 1;

    // Configurar Control del SysTick con valor 0x07 (Bits 0, 1 y 2):
    // Bit 0 (ENABLE) = 1: Habilita el contador.
    // Bit 1 (INTEN)  = 1: Habilita la INTERRUPCIÓN del SysTick.
    // Bit 2 (CLK_SRC)= 1: Usa el reloj del sistema.
    NVIC_ST_CTRL_R = 0x07;

    // Habilitar interrupciones globales (El CPU ya escuchará al SysTick).
    __asm("    cpsie   i\n");

    // Bucle infinito vacío. El CPU espera aquí mientras el SysTick cuenta en segundo plano.
    while(1) {

    }

}

// Manejador de interrupción SysTick
void SysTickHandler(void) {
    // Acción: Conmutar el LED en PN1.
    GPIO_PORTN_DATA_R ^= 0x02;
}
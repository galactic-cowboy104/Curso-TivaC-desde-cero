#include "tm4c1294ncpdt.h"
#include <stdint.h>

void timer1A_1Hz_init(void);
void timer2A_10Hz_init(void);

int main(void) {

    volatile uint32_t dummy_read;

    // Habilitar reloj para Puertos N (LEDs) y F (LED adicional).
    SYSCTL_RCGCGPIO_R |= ((1U << 12) | (1U << 5));
    dummy_read = SYSCTL_RCGCGPIO_R;
    dummy_read = SYSCTL_RCGCGPIO_R;

    // Configurar PN0 y PN1 como salidas.
    GPIO_PORTN_DIR_R |= 0x03;
    GPIO_PORTN_DEN_R |= 0x03;

    // Configurar PF4 como salida (LED en placa).
    GPIO_PORTF_DIR_R |= 0x10;
    GPIO_PORTF_DEN_R |= 0x10;

    // Deshabilitar interrupciones globales antes de inicializar.
    __asm("    cpsid   i\n");
    
    timer1A_1Hz_init();
    timer2A_10Hz_init();
    
    // Habilitar interrupciones globales (Comienza la orquesta).
    __asm("    cpsie   i\n");

    while (1) {
        // Tarea de fondo (Background): Parpadeo rápido en PN1.
        GPIO_PORTN_DATA_R ^= 0x02;
    }

}

void timer1A_1Hz_init(void) {

    volatile uint32_t dummy_read;

    // Habilitar reloj para Timer 1.
    SYSCTL_RCGCTIMER_R |= 0x02;
    dummy_read = SYSCTL_RCGCTIMER_R;
    dummy_read = SYSCTL_RCGCTIMER_R;

    // Deshabilitar Timer 1A.
    TIMER1_CTL_R &= ~0x01;
    
    // Configurar modo 16-bits (Necesario para usar el Prescaler).
    TIMER1_CFG_R = 0x04;
    
    // Configurar modo Periódico.
    TIMER1_TAMR_R |= 0x02;
    
    // Configurar el Prescaler (TAPR) en 250.
    // Expande el timer: Ciclos totales = TAILR * (TAPR + 1).
    TIMER1_TAPR_R = 250;
    
    // Cargar valor base: 64000 * 251 ≈ 16,000,000 ciclos (1 Hz).
    TIMER1_TAILR_R = 64000;
    
    // Limpiar bandera previa.
    TIMER1_ICR_R = 0x01;
    
    // Habilitar interrupción por Time-Out (Bit 0).
    TIMER1_IMR_R |= 0x01;
    
    // Habilitar Timer 1A.
    TIMER1_CTL_R |= 0x01;

    // Habilitar IRQ 21 (Timer 1A) en NVIC (EN0 cubre IRQ 0-31).
    NVIC_EN0_R |= (1U << 21);

}

void timer2A_10Hz_init(void) {

    volatile uint32_t dummy_read;

    // Habilitar reloj para Timer 2.
    SYSCTL_RCGCTIMER_R |= 0x04;
    dummy_read = SYSCTL_RCGCTIMER_R;
    dummy_read = SYSCTL_RCGCTIMER_R;

    // Deshabilitar Timer 2A.
    TIMER2_CTL_R &= ~0x01;
    
    // Configurar modo 16-bits.
    TIMER2_CFG_R = 0x04;
    
    // Configurar modo Periódico.
    TIMER2_TAMR_R |= 0x02;
    
    // Configurar Prescaler en 250.
    TIMER2_TAPR_R = 250;
    
    // Cargar valor base: 6400 * 251 ≈ 1,600,000 ciclos (10 Hz).
    TIMER2_TAILR_R = 6400;
    
    // Limpiar bandera.
    TIMER2_ICR_R = 0x01;
    
    // Habilitar máscara de interrupción.
    TIMER2_IMR_R |= 0x01;
    
    // Habilitar Timer 2A.
    TIMER2_CTL_R |= 0x01;

    // Habilitar IRQ 23 (Timer 2A) en NVIC.
    NVIC_EN0_R |= (1U << 23);

}

// Handler para Timer 1A (Debe estar registrado en startup_ccs.c).
void timer1AHandler(void) {

    // Verificar si la interrupción fue causada por Time-Out (Bit 0).
    if (TIMER1_MIS_R & 0x01) {

        // Acción: Toggle PN0 (1 Hz).
        GPIO_PORTN_DATA_R ^= 0x01;
        // Limpiar bandera de interrupción (Obligatorio).
        TIMER1_ICR_R = 0x01;

    } else {
        // Limpiar cualquier otra bandera inesperada.
        TIMER1_ICR_R = TIMER1_MIS_R;
    }

}

// Handler para Timer 2A (Debe estar registrado en startup_ccs.c).
void timer2AHandler(void) {

    // Verificar fuente de interrupción.
    if (TIMER2_MIS_R & 0x01) {

        // Acción: Toggle PF4 (10 Hz).
        GPIO_PORTF_DATA_R ^= 0x10;
        // Limpiar bandera.
        TIMER2_ICR_R = 0x01;

    } else {
        TIMER2_ICR_R = TIMER2_MIS_R;
    }

}

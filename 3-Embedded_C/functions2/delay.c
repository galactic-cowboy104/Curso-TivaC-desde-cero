#include "delay.h" // Inclusión del archivo de cabecera propio.

// Implementación de la función: Tipo 'void' (sin retorno) y parámetro 'int' (time).
void delay(int time) {

    // Variable 'volatile' para evitar que el compilador optimice (elimine) el bucle.
    int volatile delay;
    delay = 0;

    // Bucle de bloqueo hasta alcanzar el tiempo especificado.
    while(delay < time) {
        ++delay;
    }

}

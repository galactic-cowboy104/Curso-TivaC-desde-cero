#include <stdint.h> // Librería para enteros de tamaño fijo.

int main(void) {
    
    // 'volatile' para que el compilador no optimice la variable.
    volatile uint32_t counter = 0;
    
    // Variable auxiliar para los bucles.
    int i;

    // Bucle infinito.
    while (1) {
    
        // Bucle para contar hacia arriba hasta 10.
        for (i = 0; i < 10; i++) {
            counter++; // Incrementa el contador.
        }

        // Bucle para contar hacia abajo hasta 0.
        for (i = 0; i < 10; i++) {
            counter--; // Decrementa el contador.
        }

    }

}

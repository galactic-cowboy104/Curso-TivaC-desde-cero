#include <stdint.h> // Librería para enteros de tamaño fijo.

int main(void) {

    // 'volatile' evita que el compilador optimice esta variable.
    volatile uint32_t counter = 0; 
    
    // Bucle infinito.
    while (1) {
        counter++; // Incrementa el contador.
    }

}

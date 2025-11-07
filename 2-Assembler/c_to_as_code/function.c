#include <stdint.h> // Librería para enteros de tamaño fijo.

// Variable global 'num' (referenciada en ensamblador).
uint32_t num; 

// Función 'Adder' (llamada desde ensamblador).
int Adder(void) {

    // Lee 'num' (que es 100), le suma 34 y lo guarda de nuevo.
    num = num + 34;

    // Retorna el nuevo valor (134) en el registro R0.
    return(num);

}

#include <stdint.h> // Librería para enteros de tamaño fijo.

// Prototipo de la función 'Number' (definida en ensamblador).
uint32_t Number(void); 

// Variable global para guardar el resultado.
uint32_t value; 

int main() {

    // Llama a 'Number' y almacena el retorno (de R0) en 'value'.
    value = Number();
    
}

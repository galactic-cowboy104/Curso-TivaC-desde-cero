#include <stdint.h> // Librería para enteros de tamaño fijo.

// Declara 'amount' como variable externa (definida en .s).
extern uint32_t amount; 

// Prototipo de la función 'Amount_Func' (definida en .s).
uint32_t Amount_Func(void); 
// Variable global en C para guardar el valor.
uint32_t c_amount; 

int main() {

    // Llama a la función de .s. Esta función modificará 'amount'.
    Amount_Func(); 
    // Lee el valor de 'amount' (que .s puso en 89) y lo guarda en 'c_amount'.
    c_amount = amount;
     
}
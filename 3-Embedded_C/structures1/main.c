#include <stdint.h> // Librería para enteros de tamaño fijo.

// Definición de un nuevo tipo de dato estructura llamado 'Boy'.
typedef struct {
    uint8_t age;    // Miembro de la estructura para la edad (8 bits).
    uint8_t height; // Miembro de la estructura para la altura (8 bits).
} Boy;

// Declaración de dos variables globales del tipo 'Boy'.
Boy Kobe, Lebron;

int main() {

    // Accede al miembro 'age' de la variable 'Kobe' y le asigna 35.
    Kobe.age = 35;
    
    // Accede al miembro 'height' de la variable 'Kobe' y le asigna 6.
    Kobe.height = 6;

    // Lee la edad de 'Kobe', le resta 5 y guarda el resultado en la edad de 'Lebron'.
    Lebron.age = Kobe.age - 5;

}

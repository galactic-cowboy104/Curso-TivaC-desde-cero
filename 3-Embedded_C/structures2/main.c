#include <stdint.h> // Librería para enteros de tamaño fijo.

// Definición de la estructura 'Boy'.
typedef struct {
    uint8_t age;    // Miembro para la edad.
    uint8_t height; // Miembro para la altura.
} Boy;

// Variables globales del tipo 'Boy'.
Boy Kobe, Lebron;

// Definición de la estructura 'Precision'.
typedef struct {
    // Miembro que es un arreglo de 3 estructuras tipo 'Boy'.
    Boy error[3]; 
} Precision;

// Instancia global de la estructura 'Precision'.
Precision p;

int main() {

    // Variables locales para almacenar los resultados con margen de error.
    uint8_t kobe_age_with_error_high;
    uint8_t kobe_age_with_error_low;

    // Asignación directa a los miembros de la estructura 'Kobe'.
    Kobe.age = 35;
    Kobe.height = 6;

    // Cálculo usando el valor de 'Kobe' para asignar a 'Lebron'.
    Lebron.age = Kobe.age - 5;

    // Acceso anidado: Entra a la estructura 'p', selecciona el índice 0 del arreglo 'error' y asigna su 'age'.
    p.error[0].age = 1; 

    // Acceso anidado: Entra a 'p', selecciona el índice 1 del arreglo 'error' y asigna su 'height'.
    p.error[1].height = 2;

    // Suma la edad base de 'Kobe' con el valor de error almacenado en la estructura 'p'.
    kobe_age_with_error_high = Kobe.age + p.error[0].age;

    // Resta el valor de error a la edad base de 'Kobe'.
    kobe_age_with_error_low = Kobe.age - p.error[0].age;

}
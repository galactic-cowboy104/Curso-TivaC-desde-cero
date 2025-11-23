#include <stdint.h> // Librería para enteros de tamaño fijo.

int main() {

    // Entero estándar (Su tamaño depende de la arquitectura, usualmente 32 bits en ARM Cortex-M).
    int number;

    // Declaración de variables de 8 bits (1 Byte).
    int8_t x1;   // Con signo (-128 a 127).
    uint8_t x2;  // Sin signo (0 a 255).

    // Declaración de variables de 16 bits (2 Bytes).
    int16_t y1;
    uint16_t y2;

    // Declaración de variables de 32 bits (4 Bytes).
    int32_t z1;
    uint32_t z2;

    // Calcula el tamaño en bytes de la variable estándar 'int'.
    int number_size = sizeof(number);

    // Almacena el tamaño en bytes de las variables de 8 bits (Debería ser 1).
    int8_t signed8 = sizeof(x1);
    uint8_t usigned8 = sizeof(x2);

    // Almacena el tamaño en bytes de las variables de 16 bits (Debería ser 2).
    int16_t signed16 = sizeof(y1);
    uint16_t usigned16 = sizeof(y2);

    // Almacena el tamaño en bytes de las variables de 32 bits (Debería ser 4).
    int32_t signed32 = sizeof(z1);
    uint32_t usigned32 = sizeof(z2);

}

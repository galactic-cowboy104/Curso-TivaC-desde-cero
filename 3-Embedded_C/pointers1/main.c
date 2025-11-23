// Variable global inicializada en 0.
int counter = 0;

int main() {

    // Declaración de un puntero a un entero.
    int *pt;
    
    // Obtiene la dirección de memoria de 'counter' y la guarda en el puntero 'pt'.
    pt = &counter;

    // Accede al valor apuntado por 'pt' (que es 'counter') y verifica si es menor a 8.
    while(*pt < 8) {
        // Incrementa el valor almacenado en la dirección a la que apunta 'pt'.
        ++(*pt);
    }

    // Fuerza al puntero a apuntar a una dirección de memoria física específica (0x20000014).
    pt = (int *)0x20000014U;
    
    // Escribe el valor hexadecimal 0xBEEF directamente en la dirección 0x20000014.
    *pt = 0x0000BEEF;

}
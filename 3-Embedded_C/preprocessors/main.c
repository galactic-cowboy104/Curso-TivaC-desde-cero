// Definiciones de punteros a registros de hardware (Mapeo de memoria).
#define RCGCGPIO (*((unsigned int *) 0x400FE608U))   // Registro de control del reloj GPIO.
#define GPION_DIR (*((unsigned int *) 0x40064400U))   // Registro de dirección para el Puerto N.
#define GPION_DEN (*((unsigned int *) 0x4006451CU))   // Registro de habilitación digital para el Puerto N.
#define GPION_DATA (*((unsigned int *) 0x400643FCU))  // Registro de datos para el Puerto N.

// Variable global para el contador de retardo.
int delay;

int main() {

    // Habilita el reloj para el periférico GPIO Puerto N (Bit 12 activo).
    RCGCGPIO = 0x1000U;
    
    // Configura el Pin 1 del Puerto N como salida.
    GPION_DIR = 0x02U;
    
    // Habilita la función digital para el Pin 1 del Puerto N.
    GPION_DEN = 0x02U;

    // Bucle infinito.
    while(1) {

        // Reinicia el contador.
        delay = 0;
        // Bucle de retardo: Mantiene el LED encendido un tiempo.
        while(delay < 1000000) {
            GPION_DATA = 0x02U; // Pone en alto el Pin 1 (LED ON).
            ++delay;
        }

        // Reinicia el contador.
        delay = 0;
        // Bucle de retardo: Mantiene el LED apagado un tiempo.
        while(delay < 1000000) {
            GPION_DATA = 0x00U; // Pone en bajo el Pin 1 (LED OFF).
            ++delay;
        }

    }

}
// Variable global para el contador de retardo.
int delay;

int main() {

    // Declara un puntero genérico sin signo. Se usará para acceder a los registros.
    unsigned int *pt;

    // Habilitando el Clock Gating en el puerto N.
    pt = (unsigned int *)0x400FE608U;
    *pt = 0x1000U;

    // Configurando PN_1 como salida.
    pt = (unsigned int *)0x40064400U;
    *pt = 0x02U;

    // Habilitando PN_1 para función digital.
    pt = (unsigned int *)0x4006451CU;
    *pt = 0x02U;

    // Bucle while principal.
    while(1) {

        // Ejecutando primera rutina con retraso de 1000000 ciclos
        delay = 0;
        while(delay < 1000000) {
            // Prendiendo el LED conectado a PN_1.
            pt = (unsigned int *)0x400643FCU;
            *pt = 0x02U;
            ++delay;
        }

        // Ejecutando segunda rutina con retraso de 1000000 ciclos
        delay = 0;
        while(delay < 1000000) {
            // Apagando el LED conectado a PN_1.
            pt = (unsigned int *)0x400643FCU;
            *pt = 0x00U;
            ++delay;
        }
    }

}

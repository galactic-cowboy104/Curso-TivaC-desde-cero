    .thumb         ; Usar conjunto de instrucciones Thumb.
    .text          ; Sección de código.
    .align 2       ; Alinear instrucciones.

    .global main   ; Exponer 'main' al enlazador.

; --- Direcciones de Registros (Tiva C TM4C1294) ---
SYSCTL_RCGCGPIO_R: .word 0x400FE608 ; Dirección del registro de reloj GPIO.
GPIO_PORTN_DIR_R:  .word 0x40064400 ; Dirección del registro DIR del Puerto N.
GPIO_PORTN_DEN_R:  .word 0x4006451C ; Dirección del registro DEN del Puerto N.
GPIO_PORTN_DATA_R: .word 0x400643FC ; Dirección del registro DATA del Puerto N.

; --- Programa Principal ---
main:
    BL    GPION_Init ; Llamar a inicialización.

; --- Bucle Infinito ---
loop:
    BL    LED_D1_ON  ; Llamar a encender LED.
    B     loop       ; Repetir el bucle.

; --- Subrutina: Inicializar Puerto N (GPION_Init) ---
GPION_Init:

    ; 1. Habilitar el reloj para el Puerto N.
    LDR   R1, SYSCTL_RCGCGPIO_R ; Cargar dirección del registro de reloj.
    LDR   R0, [R1]              ; Leer valor actual del registro.
    ORR   R0, R0, #0x1000       ; Activar bit 12 (reloj Puerto N).
    STR   R0, [R1]              ; Escribir nuevo valor.
    NOP                         ; Pausa para estabilizar reloj.
    NOP

    ; 2. Configurar Pin PN1 (LED D1) como Salida.
    LDR   R1, GPIO_PORTN_DIR_R  ; Cargar dirección de DIR.
    LDR   R0, [R1]              ; Leer valor de DIR.
    ORR   R0, R0, #0x02         ; Poner PN1 (bit 1) como salida.
    STR   R0, [R1]              ; Escribir en DIR.

    ; 3. Habilitar función digital en Pin PN1.
    LDR   R1, GPIO_PORTN_DEN_R  ; Cargar dirección de DEN.
    LDR   R0, [R1]              ; Leer valor de DEN.
    ORR   R0, R0, #0x02         ; Habilitar digital en PN1 (bit 1).
    STR   R0, [R1]              ; Escribir en DEN.

    BX    LR                    ; Regresar de subrutina.

; --- Subrutina: Encender LED D1 (LED_D1_ON) ---
LED_D1_ON:

    ; Poner el pin PN1 en ALTO (HIGH).
    LDR   R1, GPIO_PORTN_DATA_R ; Cargar dirección de DATA.
    LDR   R0, [R1]              ; Leer valor de DATA.
    ORR   R0, R0, #0x02         ; Poner PN1 (bit 1) en ALTO.
    STR   R0, [R1]              ; Escribir en DATA (encender LED).

    BX    LR                    ; Regresar de subrutina.

    .align     ; Alinear al final.
    .end       ; Fin del archivo.
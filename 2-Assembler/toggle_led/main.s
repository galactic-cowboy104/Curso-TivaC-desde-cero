    .thumb         ; Usar conjunto de instrucciones Thumb.
    .text          ; Sección de código.
    .align 2       ; Alinear instrucciones.

    .global main   ; Exponer 'main' al enlazador.

; --- Direcciones de Registros (Tiva C TM4C1294) ---
SYSCTL_RCGCGPIO_R: .word 0x400FE608 ; Dirección del registro de reloj GPIO.
GPIO_PORTF_DIR_R:  .word 0x4005D400 ; Dirección DIR del Puerto F.
GPIO_PORTF_DEN_R:  .word 0x4005D51C ; Dirección DEN del Puerto F.
GPIO_PORTF_DATA_R: .word 0x4005D3FC ; Dirección DATA del Puerto F.
GPIO_PORTJ_DIR_R:  .word 0x40060400 ; Dirección DIR del Puerto J.
GPIO_PORTJ_DEN_R:  .word 0x4006051C ; Dirección DEN del Puerto J.
GPIO_PORTJ_DATA_R: .word 0x400603FC ; Dirección DATA del Puerto J.
GPIO_PORTJ_PUR_R:  .word 0x40060510 ; Dirección Pull-Up (PUR) del Puerto J.

DELAY_COUNT:       .word 8000       ; Valor para la subrutina de retardo.

; --- Programa Principal ---
main:
    BL    GPIO_Init ; Llamar a inicialización de puertos.

; --- Bucle Infinito ---
loop:

    LDR   R0, DELAY_COUNT ; Cargar valor de retardo en R0.
    BL    delay           ; Llamar a subrutina de retardo (antirrebote).
    BL    input           ; Llamar a leer la entrada (botón).
    CMP   R0, #0x02       ; Comprobar si el botón (PJ1) está presionado.
    BEQ   output          ; Si es igual (presionado), saltar a 'output'.

    ; Si no está presionado (apagar LED):
    LDR   R1, GPIO_PORTF_DATA_R ; Cargar dirección DATA de Puerto F.
    LDR   R0, [R1]              ; Leer valor actual del puerto.
    BIC   R0, R0, #0x01         ; Limpiar bit 0 (apagar LED PF0).
    STR   R0, [R1]              ; Escribir nuevo valor.
    B     loop                  ; Repetir el bucle.

; --- Subrutina: Leer Entrada (Botón PJ1) ---
input:

    LDR   R1, GPIO_PORTJ_DATA_R ; Cargar dirección DATA de Puerto J.
    LDR   R0, [R1]              ; Leer valor del puerto.
    EOR   R0, R0, #0x02         ; Invertir el bit 1 (PJ1) para lógica de botón.
    BX    LR                    ; Regresar de subrutina.

; --- Subrutina: Encender Salida (LED PF0) ---
output:

    MOV   R0, #0x01             ; Cargar valor #0x01 (para PF0).
    LDR   R1, GPIO_PORTF_DATA_R ; Cargar dirección DATA de Puerto F.
    STR   R0, [R1]              ; Escribir en DATA (encender LED PF0).
    B     loop                  ; Regresar al bucle principal.

; --- Subrutina: Retardo (Delay) ---
delay:

    SUBS  R0, R0, #1            ; Restar 1 al contador (R0).
    BNE   delay                 ; Si no es cero, repetir retardo.
    BX    LR                    ; Regresar de subrutina.

; --- Subrutina: Inicializar Puertos (GPIO_Init) ---
GPIO_Init:

    ; 1. Habilitar relojes (Puerto F y J).
    LDR   R1, SYSCTL_RCGCGPIO_R ; Cargar dirección del registro de reloj.
    LDR   R0, [R1]              ; Leer valor actual.
    ORR   R0, R0, #0x120        ; Activar bit 5 (Puerto F) y bit 8 (Puerto J).
    STR   R0, [R1]              ; Escribir nuevo valor.
    NOP                         ; Pausa para estabilizar relojes.
    NOP

    ; 2. Configurar Puerto F (Salida).
    LDR   R1, GPIO_PORTF_DIR_R  ; Cargar dirección DIR de Puerto F.
    MOV   R0, #0x01             ; Poner PF0 (bit 0) como salida.
    STR   R0, [R1]              ; Escribir en DIR.

    ; 3. Configurar Puerto J (Entrada).
    LDR   R1, GPIO_PORTJ_DIR_R  ; Cargar dirección DIR de Puerto J.
    LDR   R0, [R1]              ; Leer valor de DIR.
    BIC   R0, R0, #0x02         ; Poner PJ1 (bit 1) como entrada.
    STR   R0, [R1]              ; Escribir en DIR.

    ; 4. Habilitar Pull-Up en Puerto J.
    LDR   R1, GPIO_PORTJ_PUR_R  ; Cargar dirección PUR de Puerto J.
    MOV   R0, #0x02             ; Habilitar pull-up en PJ1 (bit 1).
    STR   R0, [R1]              ; Escribir en PUR.

    ; 5. Habilitar función digital (PF0 y PJ1).
    LDR   R1, GPIO_PORTF_DEN_R  ; Cargar dirección DEN de Puerto F.
    MOV   R0, #0x01             ; Habilitar digital en PF0 (bit 0).
    STR   R0, [R1]              ; Escribir en DEN.

    LDR   R1, GPIO_PORTJ_DEN_R  ; Cargar dirección DEN de Puerto J.
    MOV   R0, #0x02             ; Habilitar digital en PJ1 (bit 1).
    STR   R0, [R1]              ; Escribir en DEN.

    BX    LR                    ; Regresar de subrutina.

    .align ; Alinear al final.
    .end   ; Fin del archivo.
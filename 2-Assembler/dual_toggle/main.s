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

DELAY_COUNT:       .word 8000       ; Valor para el retardo (antirrebote).

; --- Programa Principal ---
main:
    BL    GPIO_Init ; Llamar a inicialización de puertos.

; --- Bucle Infinito ---
loop:
    LDR   R0, DELAY_COUNT ; Cargar valor de retardo en R0.
    BL    delay           ; Llamar a subrutina de retardo.
    BL    input           ; Leer estado de los botones (PJ0, PJ1).
    CMP   R0, #0x01       ; Comprobar si SW1 (PJ0) está presionado.
    BEQ   output1         ; Si es así, saltar a encender LED 1 (PF0).
    CMP   R0, #0x02       ; Comprobar si SW2 (PJ1) está presionado.
    BEQ   output2         ; Si es así, saltar a encender LED 2 (PF4).

    ; Si ningún botón está presionado (o ambos lo están):
    LDR   R1, GPIO_PORTF_DATA_R ; Cargar dirección DATA de Puerto F.
    LDR   R0, [R1]              ; Leer valor actual del puerto.
    BIC   R0, R0, #0x11         ; Limpiar bits 0 y 4 (apagar LEDs PF0 y PF4).
    STR   R0, [R1]              ; Escribir nuevo valor.
    B     loop                  ; Repetir el bucle.

; --- Subrutina: Leer Entrada (Botones PJ0, PJ1) ---
input:
    LDR   R1, GPIO_PORTJ_DATA_R ; Cargar dirección DATA de Puerto J.
    LDR   R0, [R1]              ; Leer valor del puerto.
    AND   R0, R0, #0x03         ; Aislar los bits 0 y 1 (PJ0 y PJ1).
    BX    LR                    ; Regresar de subrutina.

; --- Subrutina: Encender LED 1 (PF0) ---
output1:
    MOV   R0, #0x01             ; Cargar valor #0x01 (para PF0).
    LDR   R1, GPIO_PORTF_DATA_R ; Cargar dirección DATA de Puerto F.
    STR   R0, [R1]              ; Escribir en DATA (encender LED PF0).
    B     loop                  ; Regresar al bucle principal.

; --- Subrutina: Encender LED 2 (PF4) ---
output2:
    MOV   R0, #0x10             ; Cargar valor #0x10 (para PF4).
    LDR   R1, GPIO_PORTF_DATA_R ; Cargar dirección DATA de Puerto F.
    STR   R0, [R1]              ; Escribir en DATA (encender LED PF4).
    B     loop                  ; Regresar al bucle principal.

; --- Subrutina: Retardo (Delay) ---
delay:
    SUBS  R0, R0, #1 ; Restar 1 al contador (R0).
    BNE   delay      ; Si no es cero, repetir retardo.
    BX    LR         ; Regresar de subrutina.

; --- Subrutina: Inicializar Puertos (GPIO_Init) ---
GPIO_Init:

    ; 1. Habilitar relojes (Puerto F y J).
    LDR   R1, SYSCTL_RCGCGPIO_R ; Cargar dirección del registro de reloj.
    LDR   R0, [R1]              ; Leer valor actual.
    ORR   R0, R0, #0x120        ; Activar bit 5 (Puerto F) y bit 8 (Puerto J).
    STR   R0, [R1]              ; Escribir nuevo valor.
    NOP                         ; Pausa para estabilizar relojes.
    NOP

    ; 2. Configurar Puerto F (Salidas PF0, PF4).
    LDR   R1, GPIO_PORTF_DIR_R  ; Cargar dirección DIR de Puerto F.
    MOV   R0, #0x11             ; Poner PF0 y PF4 (bits 0, 4) como salidas.
    STR   R0, [R1]              ; Escribir en DIR.

    ; 3. Configurar Puerto J (Entradas PJ0, PJ1).
    LDR   R1, GPIO_PORTJ_DIR_R  ; Cargar dirección DIR de Puerto J.
    LDR   R0, [R1]              ; Leer valor de DIR.
    BIC   R0, R0, #0x03         ; Poner PJ0 y PJ1 (bits 0, 1) como entradas.
    STR   R0, [R1]              ; Escribir en DIR.

    ; 4. Habilitar Pull-Up en Puerto J (PJ0, PJ1).
    LDR   R1, GPIO_PORTJ_PUR_R  ; Cargar dirección PUR de Puerto J.
    MOV   R0, #0x03             ; Habilitar pull-up en PJ0 y PJ1 (bits 0, 1).
    STR   R0, [R1]              ; Escribir en PUR.
    
    ; 5. Habilitar función digital (Puertos F y J).
    LDR   R1, GPIO_PORTF_DEN_R  ; Cargar dirección DEN de Puerto F.
    MOV   R0, #0x11             ; Habilitar digital en PF0 y PF4.
    STR   R0, [R1]              ; Escribir en DEN.

    LDR   R1, GPIO_PORTJ_DEN_R  ; Cargar dirección DEN de Puerto J.
    MOV   R0, #0x03             ; Habilitar digital en PJ0 y PJ1.
    STR   R0, [R1]              ; Escribir en DEN.

    BX    LR                    ; Regresar de subrutina.

    .align ; Alinear al final.
    .end   ; Fin del archivo.
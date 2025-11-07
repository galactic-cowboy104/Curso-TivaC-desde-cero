    .thumb         ; Usar conjunto de instrucciones Thumb.
    .text          ; Sección de código.
    .align 2       ; Alinear instrucciones.

    .global Amount_Func ; Exponer 'Amount_Func' al enlazador (para C).
    .global amount      ; Exponer la variable 'amount' al enlazador (para C).

    ; Asignar 4 bytes para 'amount' en la sección BSS (datos no inicializados).
    .bss amount, 4, 4

    .text               ; Regresar a la sección de código.

amount_addr: .word amount ; Puntero a la dirección de la variable 'amount'.

; --- Función Amount_Func (Llamada desde C) ---
Amount_Func:
    LDR   R1, amount_addr  ; Cargar la dirección de 'amount' en R1.
    MOV   R0, #89          ; Cargar el valor 89 en R0.
    STR   R0, [R1]         ; Almacenar R0 en 'amount' (amount = 89).
    BX    LR               ; Regresar de subrutina (a C).

    .align         ; Alinear al final.
    .end           ; Fin del archivo.
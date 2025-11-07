    .thumb         ; Usar conjunto de instrucciones Thumb.
    .text          ; Sección de código.
    .align 2       ; Alinear instrucciones.

    .global Number ; Exponer 'Number' al enlazador (para que C la encuentre).

; --- Función Number ---
Number:
    MOV   R0, #121 ; Cargar el valor de retorno (121) en el registro R0.
    BX    LR       ; Regresar a quien llamó (al 'main' de C).

    .align         ; Alinear al final.
    .end           ; Fin del archivo.
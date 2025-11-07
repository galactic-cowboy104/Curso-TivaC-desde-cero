    .thumb         ; Usar conjunto de instrucciones Thumb.
    .text          ; Sección de código.
    .align 2       ; Alinear instrucciones.

    .global main     ; Exponer 'main' al enlazador.
    .ref num, Adder  ; Declarar símbolos externos (definidos en C).

num_addr: .word num  ; Puntero para guardar la dirección de 'num'.

main:
    LDR   R1, num_addr  ; Cargar la dirección de 'num' en R1 (R1 = &num).
    MOV   R0, #100      ; Cargar el valor 100 en R0.
    STR   R0, [R1]      ; Almacenar 100 en la variable 'num' (num = 100).
    BL    Adder         ; Llamar a la subrutina 'Adder' (definida en C).

    .align         ; Alinear al final.
    .end           ; Fin del archivo.
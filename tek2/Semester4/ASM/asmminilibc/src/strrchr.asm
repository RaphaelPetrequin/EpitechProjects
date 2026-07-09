BITS 64
SECTION .text
GLOBAL strrchr
GLOBAL rindex

rindex:
    jmp strrchr
strrchr:
    xor rax, rax        ; RAX will hold the address of the last occurrence or NULL

    test sil, sil       ; If searching for '\0'
    je .returerr

.loop:
    cmp BYTE [rdi], sil ; Compare current byte with search character
    je .update_address  ; If match, update last occurrence

    cmp BYTE [rdi], 0   ; Check for end of string (null terminator)
    je .retur           ; If reached, return last occurrence

    inc rdi             ; Move to next character
    jmp .loop           ; Repeat loop

.update_address:
    mov rax, rdi        ; Store the latest found address
    inc rdi             ; Move to next character
    jmp .loop           ; Continue searching

.returerr:
    mov rax, rdi        ; Set RAX to start of string
    jmp .find_null

.find_null:
    cmp BYTE [rax], 0   ; Find null terminator
    je .retur           ; If found, return its address
    inc rax
    jmp .find_null      ; Keep searching

.retur:
    ret

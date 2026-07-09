BITS 64
SECTION .text
GLOBAL memset

memset:
    test rdx, rdx          ; Check if RDX is zero   --> RDX = how many times we copy the char (test is used instead of cmp here)
    je .done               ; If RDX == 0, return immediately

    mov rax, rdi           ; Save original pointer (value to return)

.loop:
    mov BYTE [rdi], sil    ; Store byte value SIL at address RDI
    inc rdi                ; Move to next byte
    dec rdx                ; Decrease counter
    jnz .loop              ; Repeat if RDX != 0

.done:
    ret                    ; Return original pointer (RAX)

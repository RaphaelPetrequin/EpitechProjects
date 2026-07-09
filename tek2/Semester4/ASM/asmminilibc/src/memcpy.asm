BITS 64
SECTION .text
GLOBAL memcpy

memcpy:
    xor rax, rax
    xor rcx, rcx             ; Set index counter to 0

.loop:
    cmp rcx, rdx             ; Check if rcx >= rdx (number of bytes to copy)
    jnc .done                ; If reached, exit

    mov al, BYTE [rsi + rcx] ; Load byte from source
    mov BYTE [rdi + rcx], al ; Store byte in destination
    inc rcx                  ; Increment index
    jmp .loop                ; Repeat

.done:
    mov rax, rdi             ; Save destination pointer for return
    ret                      ; Return destination pointer

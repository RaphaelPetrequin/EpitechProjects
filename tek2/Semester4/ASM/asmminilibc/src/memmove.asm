BITS 64
SECTION .text
GLOBAL memmove

memmove:
    xor rax, rax
    xor rcx, rcx             ; Set index counter to 0

    cmp rdi, rsi
    jle .loop

    jmp .rev_loop

.loop:
    cmp rcx, rdx             ; Check if rcx >= rdx (number of bytes to copy)
    jnc .done                ; If reached, exit

    mov al, BYTE [rsi + rcx] ; Load byte from source
    mov BYTE [rdi + rcx], al ; Store byte in destination
    inc rcx                  ; Increment index
    jmp .loop                ; Repeat

.rev_loop:
    cmp rdx, 0
    je .done

    mov al, BYTE[rsi + rdx - 1]
    mov BYTE[rdi + rdx - 1], al
    dec rdx
    jmp .rev_loop

.done:
    mov rax, rdi             ; Save destination pointer for return
    ret                      ; Return destination pointer

BITS 64
SECTION .text
GLOBAL strncmp

strncmp:
    test rdx, rdx
    jz .zero

    xor rax, rax                 ; Clear RAX --> result
    xor rcx, rcx                 ; Clear RCX --> index for byte-by-byte comparison

.loop:
    cmp rcx, rdx                ; Compare the index (RCX) with the length (RDX)
    jge .zero                    ; If index >= n, stop comparing

    cmp BYTE [rdi + rcx], 0      ; If the 1st string == \0
    je .done                     ; end

    cmp BYTE [rsi + rcx], 0      ; If the 2nd string == \0
    je .done                     ; end

    mov al, BYTE [rsi + rcx]     ; Load byte from 2nd string
    cmp BYTE [rdi + rcx], al     ; Compare with byte from 1st string
    jne .done                    ; If different, stop comparing

    inc rcx                      ; Otherwise, increment index and continue looping
    jmp .loop

.done:
    mov al, BYTE [rdi + rcx]     ; Load byte from 1st string at current index
    sub al, BYTE [rsi + rcx]     ; Subtract byte from 2nd string
    movsx rax, al                ; Sign-extend the result into RAX
    ret

.zero:
    xor rax, rax
    ret
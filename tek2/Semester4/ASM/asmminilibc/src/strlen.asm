BITS 64
SECTION .text
GLOBAL strlen

strlen:
    xor rax, rax            ; set RAX register to 0, RAX will hold the string length

.loop:
    cmp BYTE [rdi + rax], 0 ; Compare the byte at address RDI + RAX with 0
    je .done                ; If CMP = 0 --> .done

    inc rax                 ; Increment RAX
    jmp .loop               ; Make a loop

.done:
    ret                     ; Return with the string length in RAX

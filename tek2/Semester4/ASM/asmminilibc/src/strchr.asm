BITS 64
SECTION .text
GLOBAL strchr
GLOBAL index

index:
    jmp strchr
strchr:
    ; RDI = pointer to the string
    ; SIL = character to search, lower 8 bits of RSI

.loop:
    cmp BYTE[rdi], sil  ; Compare the byte at the address pointed by RDI  with the value in the SIL register (SIL is a part of RSI)
    je .retur           ; Character found   --> jump to .retur

    cmp BYTE[rdi], 0    ; Compare the byte at the address pointed by RDI with 0
    je .returerr        ; End of the string --> jump to .returerr

    inc rdi             ; Move to the next byte in the string (increment RDI)
    jmp .loop           ; Make a loop

.retur:
    mov rax, rdi        ; Move the address where the character was found into RAX
    ret                 ; Return with RAX containing the address of the found character

.returerr:
    xor rax, rax        ; Set return value to NULL (0)
    ret                 ; Return with RAX = 0   --> character not found

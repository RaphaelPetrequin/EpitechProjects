BITS 64
SECTION .text
GLOBAL strcspn

strcspn:
    xor rcx, rcx                ; rcx = index

.loop_str:
    mov al, BYTE [rdi + rcx]    ; Load char from str
    test al, al                 ; if we reached null terminator
    jz .done                    ; Return RCX

    mov rdx, rsi                ; rdx = pointer to reject[]
.loop_accept:
    mov bl, BYTE [rdx]          ; Load char from reject
    test bl, bl                 ; If accept[j] == '\0', stop checking
    jz .next_char               ; Move to next str[i]

    cmp al, bl                  ; Compare str[i] with accept[j]
    je .done                   ; If match found, return count

    inc rdx                     ; Move to next char in reject[]
    jmp .loop_accept

.next_char:
    inc rcx                     ; Move to next char in str[]
    jmp .loop_str               ; Continue scanning str

.done:
    mov rax, rcx                ; Return count of scanned characters
    ret

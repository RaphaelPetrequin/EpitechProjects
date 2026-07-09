BITS 64
SECTION .text
GLOBAL strpbrk

strpbrk:
    xor rax, rax                ; Default return value (NULL)
    test rdi, rdi               ; Check if str is NULL
    jz .done
    test rsi, rsi               ; Check if accept is NULL
    jz .done

    xor rcx, rcx                ; rcx = index for str

.loop_str:
    mov al, BYTE [rdi + rcx]    ; Load char from str
    test al, al                 ; Check if we reached null terminator
    jz .done

    mov rdx, rsi                ; Pointer to accept
.loop_accept:
    mov bl, BYTE [rdx]          ; Load char from accept
    test bl, bl                 ; If accept[i] == '\0', stop checking
    jz .next_char

    cmp al, bl                  ; Compare str[i] with accept[j]
    je .found                   ; If match found, return pointer

    inc rdx                     ; Move to next char in accept[]
    jmp .loop_accept

.next_char:
    inc rcx                     ; Move to next char in str[]
    jmp .loop_str

.found:
    lea rax, [rdi + rcx]        ; Load address of the found char
.done:
    ret

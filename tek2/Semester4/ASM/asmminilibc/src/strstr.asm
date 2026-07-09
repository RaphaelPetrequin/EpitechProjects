BITS 64
SECTION .text
global strstr

strstr:
    cmp BYTE [rsi], 0          ; Check if needle (RSI) is empty -> return haystack (RDI)
    je .return_haystack

    xor rcx, rcx               ; RCX = index i de haystack

.loop:
    cmp BYTE [rdi + rcx], 0    ; if haystack[i] == '\0'
    je .return_null            ; return NULL

    mov al, [rdi + rcx]        ; al = haystack[i]
    cmp al, [rsi]              ; compare with needle[0]
    je .check_match            ; if match, try full comparison

    inc rcx
    jmp .loop

.check_match:
    xor rdx, rdx               ; RDX = j = 0
.compare_loop:
    cmp BYTE [rsi + rdx], 0    ; if needle[j] == '\0'
    je .return_match           ; return pointer to match in haystack

    lea r8, [rdi + rcx]        ; r8 = base address of potential match
    mov al, [r8 + rdx]         ; al = haystack[i + j]
    cmp al, [rsi + rdx]        ; compare haystack[i + j] with needle[j]
    jne .continue_search       ; if mismatch, go back to main loop

    inc rdx
    jmp .compare_loop          ; continue checking next characters

.continue_search:
    inc rcx
    jmp .loop

.return_match:
    lea rax, [rdi + rcx]       ; return address of match
    ret

.return_haystack:
    mov rax, rdi
    ret

.return_null:
    xor rax, rax
    ret

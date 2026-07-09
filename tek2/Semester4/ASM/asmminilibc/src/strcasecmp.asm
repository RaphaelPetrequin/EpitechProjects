BITS 64
SECTION .text
GLOBAL strcasecmp

strcasecmp:
    xor rax, rax                ; Clear RAX (result)
    xor rcx, rcx                ; Clear RCX (index)

.loop:
    mov al, BYTE [rdi + rcx]    ; Load byte from 1st string
    mov bl, BYTE [rsi + rcx]    ; Load byte from 2nd string

    jmp .toLowerAl
.resumeAl:
    jmp .toLowerBl
.resumeBl:
    test al, al                 ; If 1st string is null, exit
    je .done
    test bl, bl                 ; If 2nd string is null, exit
    je .done

    cmp al, bl
    jne .done                   ; Stop if different

    inc rcx                     ; Move to next character
    jmp .loop                   ; Repeat loop

.done:
    sub al, bl                  ; Compute difference
    movsx rax, al               ; Sign-extend to RAX
    ret

.changeAl:
    add al, 32
    jmp .resumeAl

.isUpthanAAl:
    cmp al, 'Z'
    jle .changeAl
    jmp .resumeAl

.toLowerAl:
    cmp al, 'A'
    jge .isUpthanAAl
    jmp .resumeAl

.changeBl:
    add bl, 32
    jmp .resumeBl

.isUpthanABl:
    cmp bl, 'Z'
    jle .changeBl
    jmp .resumeBl

.toLowerBl:
    cmp bl, 'A'
    jge .isUpthanABl
    jmp .resumeBl

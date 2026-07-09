{-
-- EPITECH PROJECT, 2025
-- GLaDOS
-- File description:
-- x86_64 assembly code emitter
-}

module Native.Emit (
    emitProgram,
    emitInstruction,
    emitFunction,
    emitReg,
    emitRegByte,
) where

import           Data.List    (intercalate)
import           Native.Types

emitProgram :: NativeProgram -> String
emitProgram prog =
    unlines $
        ["section .data"]
            ++ emitStrings (npStrings prog)
            ++ [ ""
               , "section .text"
               , "global _start"
               , ""
               ]
            ++ emitRuntime
            ++ concatMap emitFunction (npFunctions prog)
            ++ [ ""
               , "_start:"
               ]
            ++ map emitInstruction (npMain prog)

emitStrings :: [(Label, String)] -> [String]
emitStrings = concatMap emitString
  where
    emitString (label, str) =
        [ label ++ ":"
        , "    db " ++ formatStringBytes str ++ ", 0"
        , label ++ "_len equ $ - " ++ label
        ]

formatStringBytes :: String -> String
formatStringBytes str = intercalate ", " $ map (show . fromEnum) str

emitRuntime :: [String]
emitRuntime =
    [ "print_int:"
    , "    push rbp"
    , "    mov rbp, rsp"
    , "    sub rsp, 32"
    , "    mov rax, rdi"
    , "    mov rcx, 0"
    , "    mov r8, 10"
    , "    test rax, rax"
    , "    jns .positive"
    , "    neg rax"
    , "    mov byte [rbp-32], '-'"
    , "    mov rcx, 1"
    , ".positive:"
    , "    lea rdi, [rbp-1]"
    , "    mov byte [rdi], 10"
    , "    dec rdi"
    , ".loop:"
    , "    xor rdx, rdx"
    , "    div r8"
    , "    add dl, '0'"
    , "    mov [rdi], dl"
    , "    dec rdi"
    , "    test rax, rax"
    , "    jnz .loop"
    , "    inc rdi"
    , "    test rcx, rcx"
    , "    jz .write"
    , "    dec rdi"
    , "    mov byte [rdi], '-'"
    , ".write:"
    , "    lea rsi, [rdi]"
    , "    lea rax, [rbp]"
    , "    sub rax, rsi"
    , "    mov rdx, rax"
    , "    mov rax, 1"
    , "    mov rdi, 1"
    , "    syscall"
    , "    mov rsp, rbp"
    , "    pop rbp"
    , "    ret"
    , ""
    , "print_char:"
    , "    push rbp"
    , "    mov rbp, rsp"
    , "    sub rsp, 16"
    , "    mov [rbp-1], dil"
    , "    mov rax, 1"
    , "    mov rdi, 1"
    , "    lea rsi, [rbp-1]"
    , "    mov rdx, 1"
    , "    syscall"
    , "    mov rsp, rbp"
    , "    pop rbp"
    , "    ret"
    , ""
    ]

emitFunction :: NativeFunction -> [String]
emitFunction func =
    [ ""
    , "func_" ++ nfName func ++ ":"
    ]
        ++ map emitInstruction (nfBody func)

emitInstruction :: X86Instruction -> String
emitInstruction (MOV dst src) = "    mov " ++ emitOp dst ++ ", " ++ emitOp src
emitInstruction (ADD dst src) = "    add " ++ emitOp dst ++ ", " ++ emitOp src
emitInstruction (SUB dst src) = "    sub " ++ emitOp dst ++ ", " ++ emitOp src
emitInstruction (IMUL dst src) = "    imul " ++ emitOp dst ++ ", " ++ emitOp src
emitInstruction (IDIV src) = "    idiv " ++ emitOp src
emitInstruction CQO = "    cqo"
emitInstruction (AND dst src) = "    and " ++ emitOp dst ++ ", " ++ emitOp src
emitInstruction (OR dst src) = "    or " ++ emitOp dst ++ ", " ++ emitOp src
emitInstruction (XOR dst src) = "    xor " ++ emitOp dst ++ ", " ++ emitOp src
emitInstruction (NOT dst) = "    not " ++ emitOp dst
emitInstruction (CMP a b) = "    cmp " ++ emitOp a ++ ", " ++ emitOp b
emitInstruction (TEST a b) = "    test " ++ emitOp a ++ ", " ++ emitOp b
emitInstruction (SETE dst) = "    sete " ++ emitOpByte dst
emitInstruction (SETNE dst) = "    setne " ++ emitOpByte dst
emitInstruction (SETL dst) = "    setl " ++ emitOpByte dst
emitInstruction (SETLE dst) = "    setle " ++ emitOpByte dst
emitInstruction (SETG dst) = "    setg " ++ emitOpByte dst
emitInstruction (SETGE dst) = "    setge " ++ emitOpByte dst
emitInstruction (JMP label) = "    jmp " ++ label
emitInstruction (JE label) = "    je " ++ label
emitInstruction (JNE label) = "    jne " ++ label
emitInstruction (CALL label) = "    call " ++ label
emitInstruction RET = "    ret"
emitInstruction (PUSH src) = "    push " ++ emitOp src
emitInstruction (POP dst) = "    pop " ++ emitOp dst
emitInstruction (LEA dst src) = "    lea " ++ emitOp dst ++ ", " ++ emitOp src
emitInstruction (MOVZX dst src) = "    movzx " ++ emitOp dst ++ ", " ++ emitOpByte src
emitInstruction (LABEL label) = label ++ ":"
emitInstruction SYSCALL = "    syscall"

emitOp :: Operand -> String
emitOp (Reg r) = emitReg r
emitOp (Imm n) = show n
emitOp (Mem r off)
    | off >= 0 = "qword [" ++ emitReg r ++ "+" ++ show off ++ "]"
    | otherwise = "qword [" ++ emitReg r ++ show off ++ "]"
emitOp (MemLabel l) = "qword [" ++ l ++ "]"
emitOp (LabelOp l) = l

emitOpByte :: Operand -> String
emitOpByte (Reg r) = emitRegByte r
emitOpByte op      = emitOp op

emitReg :: Register -> String
emitReg RAX = "rax"
emitReg RBX = "rbx"
emitReg RCX = "rcx"
emitReg RDX = "rdx"
emitReg RSI = "rsi"
emitReg RDI = "rdi"
emitReg RBP = "rbp"
emitReg RSP = "rsp"
emitReg R8  = "r8"
emitReg R9  = "r9"
emitReg R10 = "r10"
emitReg R11 = "r11"
emitReg R12 = "r12"
emitReg R13 = "r13"
emitReg R14 = "r14"
emitReg R15 = "r15"

emitRegByte :: Register -> String
emitRegByte RAX = "al"
emitRegByte RBX = "bl"
emitRegByte RCX = "cl"
emitRegByte RDX = "dl"
emitRegByte RSI = "sil"
emitRegByte RDI = "dil"
emitRegByte R8  = "r8b"
emitRegByte R9  = "r9b"
emitRegByte R10 = "r10b"
emitRegByte R11 = "r11b"
emitRegByte R12 = "r12b"
emitRegByte R13 = "r13b"
emitRegByte R14 = "r14b"
emitRegByte R15 = "r15b"
emitRegByte r   = emitReg r

{-
-- EPITECH PROJECT, 2025
-- GLaDOS
-- File description:
-- Native code generation types for x86_64
-}

module Native.Types (
    Register (..),
    Operand (..),
    X86Instruction (..),
    NativeFunction (..),
    NativeProgram (..),
    Label,
    allRegisters,
    callerSaved,
    calleeSaved,
    argRegisters,
) where

import           Data.Word (Word64)

type Label = String

data Register
    = RAX
    | RBX
    | RCX
    | RDX
    | RSI
    | RDI
    | RBP
    | RSP
    | R8
    | R9
    | R10
    | R11
    | R12
    | R13
    | R14
    | R15
    deriving (Eq, Ord, Show)

allRegisters :: [Register]
allRegisters = [RAX, RBX, RCX, RDX, RSI, RDI, R8, R9, R10, R11, R12, R13, R14, R15]

callerSaved :: [Register]
callerSaved = [RAX, RCX, RDX, RSI, RDI, R8, R9, R10, R11]

calleeSaved :: [Register]
calleeSaved = [RBX, R12, R13, R14, R15]

argRegisters :: [Register]
argRegisters = [RDI, RSI, RDX, RCX, R8, R9]

data Operand
    = Reg Register
    | Imm Word64
    | Mem Register Int
    | MemLabel Label
    | LabelOp Label
    deriving (Eq, Show)

data X86Instruction
    = MOV Operand Operand
    | ADD Operand Operand
    | SUB Operand Operand
    | IMUL Operand Operand
    | IDIV Operand
    | CQO
    | AND Operand Operand
    | OR Operand Operand
    | XOR Operand Operand
    | NOT Operand
    | CMP Operand Operand
    | TEST Operand Operand
    | SETE Operand
    | SETNE Operand
    | SETL Operand
    | SETLE Operand
    | SETG Operand
    | SETGE Operand
    | JMP Label
    | JE Label
    | JNE Label
    | CALL Label
    | RET
    | PUSH Operand
    | POP Operand
    | LEA Operand Operand
    | MOVZX Operand Operand
    | LABEL Label
    | SYSCALL
    deriving (Eq, Show)

data NativeFunction = NativeFunction
    { nfName   :: String
    , nfParams :: [String]
    , nfBody   :: [X86Instruction]
    }
    deriving (Eq, Show)

data NativeProgram = NativeProgram
    { npFunctions :: [NativeFunction]
    , npMain      :: [X86Instruction]
    , npStrings   :: [(Label, String)]
    }
    deriving (Eq, Show)

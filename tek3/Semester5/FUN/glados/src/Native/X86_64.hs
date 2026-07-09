{-
-- EPITECH PROJECT, 2025
-- GLaDOS
-- File description:
-- x86_64 code generator from VM instructions
-}

module Native.X86_64 (
    compileToX86,
    compileFunction,
    compileInstructions,
) where

import qualified Data.Map.Strict as Map

import           Native.Types
import           VM.Type         (Environment, Instruction (..), Operator (..),
                                  Value (..))

type StringTable = [(Label, String)]
type VarOffset = Map.Map String Int
type CompileState = (Int, StringTable, Int)

compileToX86 :: Environment -> [Instruction] -> NativeProgram
compileToX86 env mainInsts =
    let functions = Map.toList env
        (compiledFuncs, (_, strings, _)) = compileFunctions functions (0, [], 0)
        mainCode = compileMain mainInsts
     in NativeProgram compiledFuncs mainCode strings

compileFunctions :: [(String, Value)] -> CompileState -> ([NativeFunction], CompileState)
compileFunctions [] state = ([], state)
compileFunctions ((name, VFunc params body) : rest) state =
    let (func, state') = compileFunction name params body state
        (funcs, state'') = compileFunctions rest state'
     in (func : funcs, state'')
compileFunctions (_ : rest) state = compileFunctions rest state

compileFunction :: String -> [String] -> [Instruction] -> CompileState -> (NativeFunction, CompileState)
compileFunction name params body state =
    let varOffsets = buildVarOffsets params
        stackSize = (length params + 16) * 8
        alignedSize = ((stackSize + 15) `div` 16) * 16
        prologue = functionPrologue alignedSize
        (bodyCode, state') = compileInstructions body varOffsets state
        epilogue = functionEpilogue
     in (NativeFunction name params (prologue ++ bodyCode ++ epilogue), state')

buildVarOffsets :: [String] -> VarOffset
buildVarOffsets params = Map.fromList $ zip params (map (\i -> -8 * (i + 1)) [0 ..])

functionPrologue :: Int -> [X86Instruction]
functionPrologue stackSize =
    [ PUSH (Reg RBP)
    , MOV (Reg RBP) (Reg RSP)
    , SUB (Reg RSP) (Imm $ fromIntegral stackSize)
    ]
        ++ saveArgs

saveArgs :: [X86Instruction]
saveArgs = zipWith saveArg argRegisters [0 ..]
  where
    saveArg reg i = MOV (Mem RBP (-8 * (i + 1))) (Reg reg)

functionEpilogue :: [X86Instruction]
functionEpilogue =
    [ MOV (Reg RSP) (Reg RBP)
    , POP (Reg RBP)
    , RET
    ]

compileMain :: [Instruction] -> [X86Instruction]
compileMain insts =
    let prologue = mainPrologue
        (body, _) = compileInstructions insts Map.empty (0, [], 0)
        epilogue = mainEpilogue
     in prologue ++ body ++ epilogue

mainPrologue :: [X86Instruction]
mainPrologue =
    [ PUSH (Reg RBP)
    , MOV (Reg RBP) (Reg RSP)
    , SUB (Reg RSP) (Imm 256)
    ]

mainEpilogue :: [X86Instruction]
mainEpilogue =
    [ MOV (Reg RAX) (Imm 60)
    , XOR (Reg RDI) (Reg RDI)
    , SYSCALL
    ]

compileInstructions :: [Instruction] -> VarOffset -> CompileState -> ([X86Instruction], CompileState)
compileInstructions [] _ state = ([], state)
compileInstructions (inst : rest) vars state =
    let (code, state') = compileInstruction inst vars state
        (restCode, state'') = compileInstructions rest vars state'
     in (code ++ restCode, state'')

compileInstruction :: Instruction -> VarOffset -> CompileState -> ([X86Instruction], CompileState)
compileInstruction (IPush val) _ (labelCount, strings, stackOff) =
    case val of
        VInt n ->
            ( [PUSH (Imm $ fromIntegral n)]
            , (labelCount, strings, stackOff + 1)
            )
        VBool b ->
            ( [PUSH (Imm $ if b then 1 else 0)]
            , (labelCount, strings, stackOff + 1)
            )
        VChar c ->
            ( [PUSH (Imm $ fromIntegral $ fromEnum c)]
            , (labelCount, strings, stackOff + 1)
            )
        VOp op ->
            ( compileOperator op
            , (labelCount, strings, stackOff - 1)
            )
        _ -> ([], (labelCount, strings, stackOff))
compileInstruction (IPushVar name) vars state@(lc, strs, so) =
    case Map.lookup name vars of
        Just offset ->
            (
                [ MOV (Reg RAX) (Mem RBP offset)
                , PUSH (Reg RAX)
                ]
            , (lc, strs, so + 1)
            )
        Nothing -> ([], state)
compileInstruction (IPushArg idx) _ (lc, strs, so) =
    let offset = -8 * (idx + 1)
     in (
            [ MOV (Reg RAX) (Mem RBP offset)
            , PUSH (Reg RAX)
            ]
        , (lc, strs, so + 1)
        )
compileInstruction (ISetVar name) vars (lc, strs, so) =
    case Map.lookup name vars of
        Just offset ->
            (
                [ POP (Reg RAX)
                , MOV (Mem RBP offset) (Reg RAX)
                ]
            , (lc, strs, so - 1)
            )
        Nothing ->
            (
                [ POP (Reg RAX)
                , MOV (Mem RBP (-8 * (Map.size vars + 1))) (Reg RAX)
                ]
            , (lc, strs, so - 1)
            )
compileInstruction ICall _ (lc, strs, so) =
    (
        [ POP (Reg RAX)
        , POP (Reg RBX)
        , POP (Reg RCX)
        , PUSH (Reg RAX)
        ]
    , (lc, strs, so - 2)
    )
compileInstruction (ICallFunc fname) _ (lc, strs, so) =
    ( [CALL ("func_" ++ fname)]
    , (lc, strs, so)
    )
compileInstruction IRet _ state =
    ( [POP (Reg RAX)]
    , state
    )
compileInstruction (IJumpIfFalse _offset) _ (lc, strs, so) =
    let label = "L" ++ show lc
     in (
            [ POP (Reg RAX)
            , TEST (Reg RAX) (Reg RAX)
            , JE label
            ]
        , (lc + 1, strs, so - 1)
        )
compileInstruction (IJump _) _ (lc, strs, so) =
    let label = "L" ++ show lc
     in ( [JMP label]
        , (lc + 1, strs, so)
        )
compileInstruction IPrint _ (lc, strs, so) =
    ( printInt
    , (lc, strs, so - 1)
    )
compileInstruction _ _ state = ([], state)

compileOperator :: Operator -> [X86Instruction]
compileOperator OAdd =
    [ POP (Reg RBX)
    , POP (Reg RAX)
    , ADD (Reg RAX) (Reg RBX)
    , PUSH (Reg RAX)
    ]
compileOperator OSub =
    [ POP (Reg RBX)
    , POP (Reg RAX)
    , SUB (Reg RAX) (Reg RBX)
    , PUSH (Reg RAX)
    ]
compileOperator OMul =
    [ POP (Reg RBX)
    , POP (Reg RAX)
    , IMUL (Reg RAX) (Reg RBX)
    , PUSH (Reg RAX)
    ]
compileOperator ODiv =
    [ POP (Reg RBX)
    , POP (Reg RAX)
    , CQO
    , IDIV (Reg RBX)
    , PUSH (Reg RAX)
    ]
compileOperator OMod =
    [ POP (Reg RBX)
    , POP (Reg RAX)
    , CQO
    , IDIV (Reg RBX)
    , PUSH (Reg RDX)
    ]
compileOperator OEq =
    [ POP (Reg RBX)
    , POP (Reg RAX)
    , CMP (Reg RAX) (Reg RBX)
    , SETE (Reg RAX)
    , MOVZX (Reg RAX) (Reg RAX)
    , PUSH (Reg RAX)
    ]
compileOperator ONotEq =
    [ POP (Reg RBX)
    , POP (Reg RAX)
    , CMP (Reg RAX) (Reg RBX)
    , SETNE (Reg RAX)
    , MOVZX (Reg RAX) (Reg RAX)
    , PUSH (Reg RAX)
    ]
compileOperator OLess =
    [ POP (Reg RBX)
    , POP (Reg RAX)
    , CMP (Reg RAX) (Reg RBX)
    , SETL (Reg RAX)
    , MOVZX (Reg RAX) (Reg RAX)
    , PUSH (Reg RAX)
    ]
compileOperator OLessEq =
    [ POP (Reg RBX)
    , POP (Reg RAX)
    , CMP (Reg RAX) (Reg RBX)
    , SETLE (Reg RAX)
    , MOVZX (Reg RAX) (Reg RAX)
    , PUSH (Reg RAX)
    ]
compileOperator OGreater =
    [ POP (Reg RBX)
    , POP (Reg RAX)
    , CMP (Reg RAX) (Reg RBX)
    , SETG (Reg RAX)
    , MOVZX (Reg RAX) (Reg RAX)
    , PUSH (Reg RAX)
    ]
compileOperator OGreaterEq =
    [ POP (Reg RBX)
    , POP (Reg RAX)
    , CMP (Reg RAX) (Reg RBX)
    , SETGE (Reg RAX)
    , MOVZX (Reg RAX) (Reg RAX)
    , PUSH (Reg RAX)
    ]
compileOperator OAnd =
    [ POP (Reg RBX)
    , POP (Reg RAX)
    , AND (Reg RAX) (Reg RBX)
    , PUSH (Reg RAX)
    ]
compileOperator OOr =
    [ POP (Reg RBX)
    , POP (Reg RAX)
    , OR (Reg RAX) (Reg RBX)
    , PUSH (Reg RAX)
    ]
compileOperator ONot =
    [ POP (Reg RAX)
    , XOR (Reg RAX) (Imm 1)
    , PUSH (Reg RAX)
    ]

printInt :: [X86Instruction]
printInt =
    [ POP (Reg RAX)
    , MOV (Reg RDI) (Reg RAX)
    , CALL "print_int"
    ]

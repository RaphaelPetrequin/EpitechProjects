{-
-- EPITECH PROJECT, 2025
-- GLaDOS
-- File description:
-- Native code generation module
-}

module Native.Native (
    module Native.Types,
    module Native.X86_64,
    module Native.Emit,
    module Native.ELF,
    compileToNative,
) where

import           Native.ELF
import           Native.Emit
import           Native.Types
import           Native.X86_64
import           VM.Type       (Environment, Instruction)

compileToNative :: FilePath -> Environment -> [Instruction] -> IO (Either ELFError ())
compileToNative outPath env insts = do
    let program = compileToX86 env insts
    let asmCode = emitProgram program
    let asmPath = outPath ++ ".asm"
    writeFile asmPath asmCode
    writeELF asmPath outPath

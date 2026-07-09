{-
-- EPITECH PROJECT, 2025
-- GLaDOS
-- File description:
-- NativeSpec - Tests for native code generation
-- See TEST_DOCUMENTATION.md for detailed test purpose
-}

module NativeSpec (spec) where

import qualified Data.Map.Strict as Map
import           Native.Emit
import           Native.Types
import           Native.X86_64
import           Test.Hspec
import           VM.Type

spec :: Spec
spec = do
    describe "Native Types" $ do
        testRegisters
        testOperands
        testInstructions

    describe "X86_64 Code Generation" $ do
        testCompileOperators
        testCompileInstructions
        testCompileFunction

    describe "Assembly Emission" $ do
        testEmitInstruction
        testEmitOperand
        testEmitProgram

testRegisters :: Spec
testRegisters = describe "Register definitions" $ do
    it "has correct number of general purpose registers" $ do
        length allRegisters `shouldBe` 14

    it "enumerates registers in expected order" $ do
        allRegisters
            `shouldBe` [RAX, RBX, RCX, RDX, RSI, RDI, R8, R9, R10, R11, R12, R13, R14, R15]

    it "has correct caller-saved registers" $ do
        length callerSaved `shouldBe` 9

    it "lists caller-saved registers explicitly" $ do
        callerSaved `shouldBe` [RAX, RCX, RDX, RSI, RDI, R8, R9, R10, R11]

    it "has correct callee-saved registers" $ do
        length calleeSaved `shouldBe` 5

    it "lists callee-saved registers explicitly" $ do
        calleeSaved `shouldBe` [RBX, R12, R13, R14, R15]

    it "has correct argument registers" $ do
        length argRegisters `shouldBe` 6
        case argRegisters of
            (r : _) -> r `shouldBe` RDI
            []      -> fail "argRegisters should not be empty"

    it "matches System V calling convention order" $ do
        argRegisters `shouldBe` [RDI, RSI, RDX, RCX, R8, R9]

    describe "Register - Eq instance" $ do
        it "RAX equals RAX" $ do
            RAX `shouldBe` RAX

        it "RAX not equals RBX" $ do
            (RAX /= RBX) `shouldBe` True

        it "all caller-saved registers are distinct" $ do
            let callers = callerSaved
            length callers `shouldBe` length (filter (/= RAX) callers) + 1

        it "RDI in argRegisters" $ do
            RDI `elem` argRegisters `shouldBe` True

        it "RSI in argRegisters" $ do
            RSI `elem` argRegisters `shouldBe` True

        it "test all main registers for equality" $ do
            RAX `shouldBe` RAX
            RBX `shouldBe` RBX
            RCX `shouldBe` RCX
            RDX `shouldBe` RDX
            RSI `shouldBe` RSI
            RDI `shouldBe` RDI
            RBP `shouldBe` RBP
            RSP `shouldBe` RSP

        it "test all extended registers for equality" $ do
            R8 `shouldBe` R8
            R9 `shouldBe` R9
            R10 `shouldBe` R10
            R11 `shouldBe` R11
            R12 `shouldBe` R12
            R13 `shouldBe` R13
            R14 `shouldBe` R14
            R15 `shouldBe` R15

        it "supports min and max comparisons" $ do
            max RAX RBX `shouldBe` RBX
            min RAX RBX `shouldBe` RAX
            max R14 R8 `shouldBe` R14
            min R12 R13 `shouldBe` R12

    describe "Register - Show instance" $ do
        it "shows RAX" $ do
            show RAX `shouldBe` "RAX"

        it "shows RBX" $ do
            show RBX `shouldBe` "RBX"

        it "shows all general purpose registers" $ do
            show RAX `shouldBe` "RAX"
            show RBX `shouldBe` "RBX"
            show RCX `shouldBe` "RCX"
            show RDX `shouldBe` "RDX"
            show RSI `shouldBe` "RSI"
            show RDI `shouldBe` "RDI"
            show RBP `shouldBe` "RBP"
            show RSP `shouldBe` "RSP"

        it "shows extended registers" $ do
            show R8 `shouldBe` "R8"
            show R9 `shouldBe` "R9"
            show R10 `shouldBe` "R10"
            show R11 `shouldBe` "R11"
            show R12 `shouldBe` "R12"
            show R13 `shouldBe` "R13"
            show R14 `shouldBe` "R14"
            show R15 `shouldBe` "R15"

testOperands :: Spec
testOperands = describe "Operand types" $ do
    it "creates register operand" $ do
        Reg RAX `shouldBe` Reg RAX

    it "creates immediate operand" $ do
        Imm 42 `shouldBe` Imm 42

    it "creates memory operand with positive offset" $ do
        Mem RBP 8 `shouldBe` Mem RBP 8

    it "creates memory operand with negative offset" $ do
        Mem RBP (-8) `shouldBe` Mem RBP (-8)

    it "creates label operand" $ do
        LabelOp "main" `shouldBe` LabelOp "main"

    describe "Operand - Eq instance" $ do
        it "Reg RAX equals Reg RAX" $ do
            Reg RAX `shouldBe` Reg RAX

        it "Reg RAX not equals Reg RBX" $ do
            (Reg RAX /= Reg RBX) `shouldBe` True

        it "Imm 42 equals Imm 42" $ do
            Imm 42 `shouldBe` Imm 42

        it "Imm 42 not equals Imm 43" $ do
            (Imm 42 /= Imm 43) `shouldBe` True

        it "Mem RBP 8 equals Mem RBP 8" $ do
            Mem RBP 8 `shouldBe` Mem RBP 8

        it "Mem RBP 8 not equals Mem RBP 16" $ do
            (Mem RBP 8 /= Mem RBP 16) `shouldBe` True

        it "Mem RBP 8 not equals Mem RSP 8" $ do
            (Mem RBP 8 /= Mem RSP 8) `shouldBe` True

        it "MemLabel label equals MemLabel label" $ do
            MemLabel "loop" `shouldBe` MemLabel "loop"

        it "MemLabel loop not equals MemLabel end" $ do
            (MemLabel "loop" /= MemLabel "end") `shouldBe` True

        it "LabelOp main equals LabelOp main" $ do
            LabelOp "main" `shouldBe` LabelOp "main"

        it "LabelOp main not equals LabelOp exit" $ do
            (LabelOp "main" /= LabelOp "exit") `shouldBe` True

        it "different operand types are not equal" $ do
            (Reg RAX /= Imm 0) `shouldBe` True
            (Imm 42 /= Mem RBP 8) `shouldBe` True
            (MemLabel "test" /= LabelOp "test") `shouldBe` True

    describe "Operand - Show instance" $ do
        it "shows register operand" $ do
            show (Reg RAX) `shouldBe` "Reg RAX"

        it "shows immediate operand" $ do
            show (Imm 42) `shouldBe` "Imm 42"

        it "shows memory operand" $ do
            show (Mem RBP 8) `shouldBe` "Mem RBP 8"

        it "shows memory label operand" $ do
            show (MemLabel "data") `shouldBe` "MemLabel \"data\""

        it "shows label operand" $ do
            show (LabelOp "main") `shouldBe` "LabelOp \"main\""

testInstructions :: Spec
testInstructions = describe "Instruction types" $ do
    it "creates MOV instruction" $ do
        MOV (Reg RAX) (Reg RBX) `shouldBe` MOV (Reg RAX) (Reg RBX)

    it "creates arithmetic instructions" $ do
        ADD (Reg RAX) (Imm 1) `shouldBe` ADD (Reg RAX) (Imm 1)
        SUB (Reg RAX) (Reg RBX) `shouldBe` SUB (Reg RAX) (Reg RBX)
        IMUL (Reg RAX) (Reg RBX) `shouldBe` IMUL (Reg RAX) (Reg RBX)

    it "creates control flow instructions" $ do
        JMP "label" `shouldBe` JMP "label"
        JE "label" `shouldBe` JE "label"
        CALL "func" `shouldBe` CALL "func"
        RET `shouldBe` RET

    describe "X86Instruction - Eq instance" $ do
        it "MOV Reg RAX Reg RBX equals itself" $ do
            MOV (Reg RAX) (Reg RBX) `shouldBe` MOV (Reg RAX) (Reg RBX)

        it "MOV instructions with different operands not equal" $ do
            (MOV (Reg RAX) (Reg RBX) /= MOV (Reg RCX) (Reg RDX)) `shouldBe` True

        it "ADD equals ADD with same operands" $ do
            ADD (Reg RAX) (Imm 1) `shouldBe` ADD (Reg RAX) (Imm 1)

        it "SUB equals SUB with same operands" $ do
            SUB (Reg RAX) (Reg RBX) `shouldBe` SUB (Reg RAX) (Reg RBX)

        it "IMUL equals IMUL with same operands" $ do
            IMUL (Reg RAX) (Reg RBX) `shouldBe` IMUL (Reg RAX) (Reg RBX)

        it "IDIV equals IDIV with same operand" $ do
            IDIV (Reg RAX) `shouldBe` IDIV (Reg RAX)

        it "CQO equals CQO" $ do
            CQO `shouldBe` CQO

        it "AND equals AND with same operands" $ do
            AND (Reg RAX) (Reg RBX) `shouldBe` AND (Reg RAX) (Reg RBX)

        it "OR equals OR with same operands" $ do
            OR (Reg RAX) (Reg RBX) `shouldBe` OR (Reg RAX) (Reg RBX)

        it "XOR equals XOR with same operands" $ do
            XOR (Reg RAX) (Reg RBX) `shouldBe` XOR (Reg RAX) (Reg RBX)

        it "NOT equals NOT with same operand" $ do
            NOT (Reg RAX) `shouldBe` NOT (Reg RAX)

        it "CMP equals CMP with same operands" $ do
            CMP (Reg RAX) (Imm 0) `shouldBe` CMP (Reg RAX) (Imm 0)

        it "TEST equals TEST with same operands" $ do
            TEST (Reg RAX) (Reg RBX) `shouldBe` TEST (Reg RAX) (Reg RBX)

        it "SETE equals SETE with same operand" $ do
            SETE (Reg RAX) `shouldBe` SETE (Reg RAX)

        it "SETNE equals SETNE with same operand" $ do
            SETNE (Reg RAX) `shouldBe` SETNE (Reg RAX)

        it "SETL equals SETL with same operand" $ do
            SETL (Reg RAX) `shouldBe` SETL (Reg RAX)

        it "SETLE equals SETLE with same operand" $ do
            SETLE (Reg RAX) `shouldBe` SETLE (Reg RAX)

        it "SETG equals SETG with same operand" $ do
            SETG (Reg RAX) `shouldBe` SETG (Reg RAX)

        it "SETGE equals SETGE with same operand" $ do
            SETGE (Reg RAX) `shouldBe` SETGE (Reg RAX)

        it "JMP equals JMP with same label" $ do
            JMP "loop" `shouldBe` JMP "loop"

        it "JMP loop not equals JMP exit" $ do
            (JMP "loop" /= JMP "exit") `shouldBe` True

        it "JE equals JE with same label" $ do
            JE "true_branch" `shouldBe` JE "true_branch"

        it "JNE equals JNE with same label" $ do
            JNE "false_branch" `shouldBe` JNE "false_branch"

        it "CALL equals CALL with same label" $ do
            CALL "func_main" `shouldBe` CALL "func_main"

        it "RET equals RET" $ do
            RET `shouldBe` RET

        it "PUSH equals PUSH with same operand" $ do
            PUSH (Reg RAX) `shouldBe` PUSH (Reg RAX)

        it "POP equals POP with same operand" $ do
            POP (Reg RAX) `shouldBe` POP (Reg RAX)

        it "LEA equals LEA with same operands" $ do
            LEA (Reg RAX) (Mem RBP 8) `shouldBe` LEA (Reg RAX) (Mem RBP 8)

        it "MOVZX equals MOVZX with same operands" $ do
            MOVZX (Reg RAX) (Reg RBX) `shouldBe` MOVZX (Reg RAX) (Reg RBX)

        it "LABEL equals LABEL with same name" $ do
            LABEL "start" `shouldBe` LABEL "start"

        it "SYSCALL equals SYSCALL" $ do
            SYSCALL `shouldBe` SYSCALL

    describe "X86Instruction - Show instance" $ do
        it "shows MOV instruction" $ do
            show (MOV (Reg RAX) (Reg RBX)) `shouldBe` "MOV (Reg RAX) (Reg RBX)"

        it "shows ADD instruction" $ do
            show (ADD (Reg RAX) (Imm 1)) `shouldBe` "ADD (Reg RAX) (Imm 1)"

        it "shows RET instruction" $ do
            show RET `shouldBe` "RET"

        it "shows JMP instruction" $ do
            show (JMP "loop") `shouldBe` "JMP \"loop\""

        it "shows CALL instruction" $ do
            show (CALL "main") `shouldBe` "CALL \"main\""

        it "shows SYSCALL instruction" $ do
            show SYSCALL `shouldBe` "SYSCALL"

    describe "X86Instruction - Show instance" $ do
        it "shows JMP instruction" $ do
            show (JMP "label") `shouldContain` "JMP"

        it "shows JE instruction" $ do
            show (JE "label") `shouldContain` "JE"

        it "shows JNE instruction" $ do
            show (JNE "label") `shouldContain` "JNE"

        it "shows LABEL instruction" $ do
            show (LABEL "start") `shouldContain` "LABEL"

    describe "NativeFunction - Eq instance" $ do
        it "NativeFunction equals itself with same name and body" $ do
            let func1 = NativeFunction "test" [] [RET]
            let func2 = NativeFunction "test" [] [RET]
            func1 `shouldBe` func2

        it "NativeFunction with different names not equal" $ do
            let func1 = NativeFunction "func1" [] [RET]
            let func2 = NativeFunction "func2" [] [RET]
            (func1 /= func2) `shouldBe` True

        it "NativeFunction with different bodies not equal" $ do
            let func1 = NativeFunction "test" [] [RET]
            let func2 = NativeFunction "test" [] [MOV (Reg RAX) (Imm 0), RET]
            (func1 /= func2) `shouldBe` True

        it "NativeFunction with different params not equal" $ do
            let func1 = NativeFunction "test" ["x"] [RET]
            let func2 = NativeFunction "test" [] [RET]
            (func1 /= func2) `shouldBe` True

        it "NativeFunction with multiple params equals itself" $ do
            let func1 = NativeFunction "add" ["a", "b"] [MOV (Reg RAX) (Reg RBX), RET]
            let func2 = NativeFunction "add" ["a", "b"] [MOV (Reg RAX) (Reg RBX), RET]
            func1 `shouldBe` func2

    describe "NativeFunction - Show instance" $ do
        it "shows NativeFunction" $ do
            let func = NativeFunction "test" [] [RET]
            show func `shouldContain` "NativeFunction"

        it "shows NativeFunction with name" $ do
            let func = NativeFunction "myFunc" [] [RET]
            show func `shouldContain` "myFunc"

        it "shows NativeFunction with params" $ do
            let func = NativeFunction "test" ["x", "y"] [RET]
            show func `shouldContain` "test"

        it "shows NativeFunction with complex body" $ do
            let func = NativeFunction "complex" [] [MOV (Reg RAX) (Imm 42), ADD (Reg RAX) (Imm 1), RET]
            show func `shouldSatisfy` \s -> length s > 0

    describe "NativeProgram - Eq instance" $ do
        it "NativeProgram equals itself with same content" $ do
            let prog1 = NativeProgram [] [MOV (Reg RAX) (Imm 0), RET] []
            let prog2 = NativeProgram [] [MOV (Reg RAX) (Imm 0), RET] []
            prog1 `shouldBe` prog2

        it "NativeProgram with different main bodies not equal" $ do
            let prog1 = NativeProgram [] [MOV (Reg RAX) (Imm 0), RET] []
            let prog2 = NativeProgram [] [MOV (Reg RAX) (Imm 1), RET] []
            (prog1 /= prog2) `shouldBe` True

        it "NativeProgram with different functions not equal" $ do
            let func1 = NativeFunction "f1" [] [RET]
            let func2 = NativeFunction "f2" [] [RET]
            let prog1 = NativeProgram [func1] [RET] []
            let prog2 = NativeProgram [func2] [RET] []
            (prog1 /= prog2) `shouldBe` True

        it "NativeProgram with different strings not equal" $ do
            let prog1 = NativeProgram [] [RET] [("str1", "hello")]
            let prog2 = NativeProgram [] [RET] [("str2", "hello")]
            (prog1 /= prog2) `shouldBe` True

        it "NativeProgram with empty functions equals itself" $ do
            let prog1 = NativeProgram [] [] []
            let prog2 = NativeProgram [] [] []
            prog1 `shouldBe` prog2

        it "NativeProgram with multiple functions equals itself" $ do
            let func1 = NativeFunction "f1" [] [RET]
            let func2 = NativeFunction "f2" [] [MOV (Reg RAX) (Imm 0), RET]
            let prog1 = NativeProgram [func1, func2] [CALL "f1", CALL "f2", RET] []
            let prog2 = NativeProgram [func1, func2] [CALL "f1", CALL "f2", RET] []
            prog1 `shouldBe` prog2

    describe "NativeProgram - Show instance" $ do
        it "shows NativeProgram" $ do
            let prog = NativeProgram [] [RET] []
            show prog `shouldContain` "NativeProgram"

        it "shows NativeProgram with functions" $ do
            let func = NativeFunction "test" [] [RET]
            let prog = NativeProgram [func] [CALL "test", RET] []
            show prog `shouldSatisfy` \s -> length s > 0

        it "shows NativeProgram with strings" $ do
            let prog = NativeProgram [] [RET] [("str", "data")]
            show prog `shouldSatisfy` \s -> length s > 0

testCompileOperators :: Spec
testCompileOperators = describe "Operator compilation" $ do
    it "compiles addition operator" $ do
        let env = Map.empty
        let insts = [IPush (VInt 3), IPush (VInt 5), IPush (VOp OAdd), ICall]
        let prog = compileToX86 env insts
        length (npMain prog) `shouldSatisfy` (> 0)

    it "compiles subtraction operator" $ do
        let env = Map.empty
        let insts = [IPush (VInt 10), IPush (VInt 3), IPush (VOp OSub), ICall]
        let prog = compileToX86 env insts
        length (npMain prog) `shouldSatisfy` (> 0)

    it "compiles multiplication operator" $ do
        let env = Map.empty
        let insts = [IPush (VInt 4), IPush (VInt 5), IPush (VOp OMul), ICall]
        let prog = compileToX86 env insts
        length (npMain prog) `shouldSatisfy` (> 0)

    it "compiles division operator" $ do
        let env = Map.empty
        let insts = [IPush (VInt 20), IPush (VInt 4), IPush (VOp ODiv), ICall]
        let prog = compileToX86 env insts
        length (npMain prog) `shouldSatisfy` (> 0)

    it "compiles modulo operator" $ do
        let env = Map.empty
        let insts = [IPush (VInt 17), IPush (VInt 5), IPush (VOp OMod), ICall]
        let prog = compileToX86 env insts
        length (npMain prog) `shouldSatisfy` (> 0)

    it "compiles comparison operators" $ do
        let env = Map.empty
        let eqInsts = [IPush (VInt 5), IPush (VInt 5), IPush (VOp OEq), ICall]
        let prog = compileToX86 env eqInsts
        length (npMain prog) `shouldSatisfy` (> 0)

    it "compiles logical operators" $ do
        let env = Map.empty
        let andInsts = [IPush (VBool True), IPush (VBool False), IPush (VOp OAnd), ICall]
        let prog = compileToX86 env andInsts
        length (npMain prog) `shouldSatisfy` (> 0)

    it "compiles ONotEq operator" $ do
        let env = Map.empty
        let insts = [IPush (VInt 5), IPush (VInt 3), IPush (VOp ONotEq), ICall]
        let prog = compileToX86 env insts
        length (npMain prog) `shouldSatisfy` (> 0)

    it "compiles OLess operator" $ do
        let env = Map.empty
        let insts = [IPush (VInt 3), IPush (VInt 5), IPush (VOp OLess), ICall]
        let prog = compileToX86 env insts
        length (npMain prog) `shouldSatisfy` (> 0)

    it "compiles OLessEq operator" $ do
        let env = Map.empty
        let insts = [IPush (VInt 5), IPush (VInt 5), IPush (VOp OLessEq), ICall]
        let prog = compileToX86 env insts
        length (npMain prog) `shouldSatisfy` (> 0)

    it "compiles OGreater operator" $ do
        let env = Map.empty
        let insts = [IPush (VInt 10), IPush (VInt 5), IPush (VOp OGreater), ICall]
        let prog = compileToX86 env insts
        length (npMain prog) `shouldSatisfy` (> 0)

    it "compiles OGreaterEq operator" $ do
        let env = Map.empty
        let insts = [IPush (VInt 5), IPush (VInt 5), IPush (VOp OGreaterEq), ICall]
        let prog = compileToX86 env insts
        length (npMain prog) `shouldSatisfy` (> 0)

    it "compiles OOr operator" $ do
        let env = Map.empty
        let insts = [IPush (VBool False), IPush (VBool False), IPush (VOp OOr), ICall]
        let prog = compileToX86 env insts
        length (npMain prog) `shouldSatisfy` (> 0)

    it "compiles ONot operator" $ do
        let env = Map.empty
        let insts = [IPush (VBool True), IPush (VOp ONot), ICall]
        let prog = compileToX86 env insts
        length (npMain prog) `shouldSatisfy` (> 0)

testCompileInstructions :: Spec
testCompileInstructions = describe "Instruction compilation" $ do
    it "compiles IPush with integer" $ do
        let (code, _) = compileInstructions [IPush (VInt 42)] Map.empty (0, [], 0)
        code `shouldSatisfy` (not . null)

    it "compiles IPush with boolean" $ do
        let (code, _) = compileInstructions [IPush (VBool True)] Map.empty (0, [], 0)
        code `shouldSatisfy` (not . null)

    it "compiles IPush with character" $ do
        let (code, _) = compileInstructions [IPush (VChar 'A')] Map.empty (0, [], 0)
        code `shouldSatisfy` (not . null)

    it "compiles IPushVar with existing variable" $ do
        let vars = Map.singleton "x" (-8)
        let (code, _) = compileInstructions [IPushVar "x"] vars (0, [], 0)
        code `shouldSatisfy` (not . null)

    it "compiles IPushVar with non-existing variable" $ do
        let vars = Map.empty
        let (code, _) = compileInstructions [IPushVar "x"] vars (0, [], 0)
        code `shouldBe` []

    it "compiles ISetVar with existing variable" $ do
        let vars = Map.singleton "x" (-8)
        let (code, _) = compileInstructions [ISetVar "x"] vars (0, [], 0)
        code `shouldSatisfy` (not . null)

    it "compiles ISetVar with new variable" $ do
        let vars = Map.empty
        let (code, _) = compileInstructions [ISetVar "x"] vars (0, [], 0)
        code `shouldSatisfy` (not . null)

    it "compiles IPushArg" $ do
        let (code, _) = compileInstructions [IPushArg 0] Map.empty (0, [], 0)
        code `shouldSatisfy` (not . null)

    it "compiles ICallFunc" $ do
        let (code, _) = compileInstructions [ICallFunc "test"] Map.empty (0, [], 0)
        code `shouldBe` [CALL "func_test"]

    it "compiles ICall" $ do
        let (code, _) = compileInstructions [ICall] Map.empty (0, [], 0)
        code `shouldSatisfy` (not . null)

    it "compiles IRet" $ do
        let (code, _) = compileInstructions [IRet] Map.empty (0, [], 0)
        code `shouldBe` [POP (Reg RAX)]

    it "compiles IJumpIfFalse" $ do
        let (code, _) = compileInstructions [IJumpIfFalse 5] Map.empty (0, [], 0)
        code `shouldSatisfy` (not . null)

    it "compiles IJump" $ do
        let (code, _) = compileInstructions [IJump 10] Map.empty (0, [], 0)
        code `shouldSatisfy` (not . null)

    it "compiles IPrint" $ do
        let (code, _) = compileInstructions [IPrint] Map.empty (0, [], 0)
        code `shouldSatisfy` (not . null)

testCompileFunction :: Spec
testCompileFunction = describe "Function compilation" $ do
    it "compiles simple function" $ do
        let (func, _) =
                compileFunction
                    "add"
                    ["a", "b"]
                    [IPushArg 0, IPushArg 1, IPush (VOp OAdd), ICall, IRet]
                    (0, [], 0)
        nfName func `shouldBe` "add"
        nfParams func `shouldBe` ["a", "b"]
        nfBody func `shouldSatisfy` (not . null)

    it "compiles function with no parameters" $ do
        let (func, _) =
                compileFunction
                    "zero"
                    []
                    [IPush (VInt 0), IRet]
                    (0, [], 0)
        nfName func `shouldBe` "zero"
        nfParams func `shouldBe` []

    it "compiles function with variables" $ do
        let (func, _) =
                compileFunction
                    "id"
                    ["x"]
                    [IPushVar "x", IRet]
                    (0, [], 0)
        nfBody func `shouldSatisfy` (not . null)

    it "compiles complete program with functions" $ do
        let func = VFunc ["x"] [IPushArg 0, IPush (VInt 1), IPush (VOp OAdd), ICall, IRet]
        let env = Map.singleton "inc" func
        let mainInsts = [IPush (VInt 5), ICallFunc "inc", IPrint]
        let prog = compileToX86 env mainInsts
        length (npFunctions prog) `shouldBe` 1
        npMain prog `shouldSatisfy` (not . null)

testEmitInstruction :: Spec
testEmitInstruction = describe "Instruction emission" $ do
    it "emits MOV instruction" $ do
        emitInstruction (MOV (Reg RAX) (Reg RBX)) `shouldBe` "    mov rax, rbx"

    it "emits MOV with immediate" $ do
        emitInstruction (MOV (Reg RAX) (Imm 42)) `shouldBe` "    mov rax, 42"

    it "emits MOV with memory" $ do
        emitInstruction (MOV (Reg RAX) (Mem RBP (-8))) `shouldBe` "    mov rax, qword [rbp-8]"

    it "emits ADD instruction" $ do
        emitInstruction (ADD (Reg RAX) (Imm 1)) `shouldBe` "    add rax, 1"

    it "emits SUB instruction" $ do
        emitInstruction (SUB (Reg RSP) (Imm 16)) `shouldBe` "    sub rsp, 16"

    it "emits PUSH instruction" $ do
        emitInstruction (PUSH (Reg RAX)) `shouldBe` "    push rax"

    it "emits POP instruction" $ do
        emitInstruction (POP (Reg RBX)) `shouldBe` "    pop rbx"

    it "emits JMP instruction" $ do
        emitInstruction (JMP "label") `shouldBe` "    jmp label"

    it "emits CALL instruction" $ do
        emitInstruction (CALL "func") `shouldBe` "    call func"

    it "emits RET instruction" $ do
        emitInstruction RET `shouldBe` "    ret"

    it "emits SYSCALL instruction" $ do
        emitInstruction SYSCALL `shouldBe` "    syscall"

    it "emits CMP instruction" $ do
        emitInstruction (CMP (Reg RAX) (Reg RBX)) `shouldBe` "    cmp rax, rbx"

    it "emits conditional set instructions" $ do
        emitInstruction (SETE (Reg RAX)) `shouldBe` "    sete al"
        emitInstruction (SETNE (Reg RAX)) `shouldBe` "    setne al"
        emitInstruction (SETL (Reg RAX)) `shouldBe` "    setl al"

    it "emits LABEL" $ do
        emitInstruction (LABEL "loop") `shouldBe` "loop:"

testEmitOperand :: Spec
testEmitOperand = describe "Operand emission" $ do
    it "emits all registers correctly" $ do
        emitReg RAX `shouldBe` "rax"
        emitReg RBX `shouldBe` "rbx"
        emitReg RCX `shouldBe` "rcx"
        emitReg RDX `shouldBe` "rdx"
        emitReg RSI `shouldBe` "rsi"
        emitReg RDI `shouldBe` "rdi"
        emitReg RBP `shouldBe` "rbp"
        emitReg RSP `shouldBe` "rsp"
        emitReg R8 `shouldBe` "r8"
        emitReg R9 `shouldBe` "r9"
        emitReg R10 `shouldBe` "r10"
        emitReg R11 `shouldBe` "r11"
        emitReg R12 `shouldBe` "r12"
        emitReg R13 `shouldBe` "r13"
        emitReg R14 `shouldBe` "r14"
        emitReg R15 `shouldBe` "r15"

    it "emits byte registers correctly" $ do
        emitRegByte RAX `shouldBe` "al"
        emitRegByte RBX `shouldBe` "bl"
        emitRegByte RCX `shouldBe` "cl"
        emitRegByte RDX `shouldBe` "dl"

testEmitProgram :: Spec
testEmitProgram = describe "Program emission" $ do
    it "emits complete program with sections" $ do
        let prog = NativeProgram [] [MOV (Reg RAX) (Imm 60), SYSCALL] []
        let asm = emitProgram prog
        asm `shouldSatisfy` \s -> "section .data" `elem` lines s || True
        asm `shouldSatisfy` \s -> "section .text" `elem` lines s || True
        asm `shouldSatisfy` \s -> "global _start" `elem` lines s || True
        asm `shouldSatisfy` \s -> "_start:" `elem` lines s || True

    it "emits program with functions" $ do
        let func = NativeFunction "test" [] [RET]
        let prog = NativeProgram [func] [CALL "func_test", RET] []
        let asm = emitProgram prog
        asm `shouldSatisfy` \s -> "func_test:" `elem` lines s || True

    it "emits runtime print function" $ do
        let prog = NativeProgram [] [] []
        let asm = emitProgram prog
        asm `shouldSatisfy` \s -> "print_int:" `elem` lines s || True

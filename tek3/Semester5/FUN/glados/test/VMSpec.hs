{-
-- EPITECH PROJECT, 2025
-- GLaDOS
-- File description:
-- VMSpec - Tests for the Virtual Machine
-- See TEST_DOCUMENTATION.md for detailed test purpose
-}

module VMSpec (spec) where

import qualified Data.Map.Strict as Map
import           Memory.Types    (Pointer (..), isNullPtr)
import           Test.Hspec
import           Util.List       (mkRuntimeList)
import           Util.String     (mkRuntimeString, runtimeContent)
import           VM.Exec         (exec, execWithEnv)
import           VM.Type         (Instruction (..), Operator (..), Value (..))

spec :: Spec
spec = do
    describe "VM - Basic Instructions" $ do
        it "pushes and returns integer" $ do
            exec [] [IPush (VInt 42), IRet] [] `shouldBe` Right (VInt 42)

        it "pushes and returns boolean" $ do
            exec [] [IPush (VBool True), IRet] [] `shouldBe` Right (VBool True)

        it "pushes argument by index" $ do
            exec [VInt 10, VInt 20] [IPushArg 1, IRet] []
                `shouldBe` Right (VInt 20)

    describe "VM - Arithmetic Operations" $ do
        it "adds two integers" $ do
            exec [] [IPush (VInt 3), IPush (VInt 5), IPush (VOp OAdd), ICall, IRet] []
                `shouldBe` Right (VInt 8)

        it "subtracts two integers" $ do
            -- Stack: push 3 first, then 10, so 10 - 3 = 7
            exec [] [IPush (VInt 3), IPush (VInt 10), IPush (VOp OSub), ICall, IRet] []
                `shouldBe` Right (VInt 7)

        it "multiplies two integers" $ do
            exec [] [IPush (VInt 4), IPush (VInt 5), IPush (VOp OMul), ICall, IRet] []
                `shouldBe` Right (VInt 20)

        it "repeats char when integer is pushed last (covering both operand orders)" $ do
            exec [] [IPush (VChar '#'), IPush (VInt 3), IPush (VOp OMul), ICall, IRet] []
                `shouldBe` Right (VString (mkRuntimeString "###"))

        it "repeats string by multiplying with integer" $ do
            exec [] [IPush (VInt 3), IPush (VString (mkRuntimeString "ha")), IPush (VOp OMul), ICall, IRet] []
                `shouldBe` Right (VString (mkRuntimeString "hahaha"))

        it "repeats char by multiplying with integer" $ do
            exec [] [IPush (VInt 4), IPush (VChar '*'), IPush (VOp OMul), ICall, IRet] []
                `shouldBe` Right (VString (mkRuntimeString "****"))

        it "removes substring when subtracting strings" $ do
            exec
                []
                [ IPush (VString (mkRuntimeString "world"))
                , IPush (VString (mkRuntimeString "Hello world!"))
                , IPush (VOp OSub)
                , ICall
                , IRet
                ]
                []
                `shouldBe` Right (VString (mkRuntimeString "Hello !"))

        it "removes characters when subtracting char from string" $ do
            exec
                []
                [ IPush (VChar 't')
                , IPush (VString (mkRuntimeString "test"))
                , IPush (VOp OSub)
                , ICall
                , IRet
                ]
                []
                `shouldBe` Right (VString (mkRuntimeString "es"))

        it "divides string by positive integer" $ do
            exec
                []
                [ IPush (VInt 2)
                , IPush (VString (mkRuntimeString "test"))
                , IPush (VOp ODiv)
                , ICall
                , IRet
                ]
                []
                `shouldBe` Right (VString (mkRuntimeString "te"))

        it "divides two integers" $ do
            exec [] [IPush (VInt 2), IPush (VInt 10), IPush (VOp ODiv), ICall, IRet] []
                `shouldBe` Right (VInt 5)

        it "computes modulo" $ do
            exec [] [IPush (VInt 3), IPush (VInt 10), IPush (VOp OMod), ICall, IRet] []
                `shouldBe` Right (VInt 1)

    describe "VM - Division by Zero" $ do
        it "returns error on division by zero" $ do
            exec [] [IPush (VInt 0), IPush (VInt 10), IPush (VOp ODiv), ICall, IRet] []
                `shouldBe` Left "Runtime error: division by zero"

        it "returns error on modulo by zero" $ do
            exec [] [IPush (VInt 0), IPush (VInt 10), IPush (VOp OMod), ICall, IRet] []
                `shouldBe` Left "Runtime error: modulo by zero"

    describe "VM - Comparison Operations" $ do
        it "compares equality" $ do
            exec [] [IPush (VInt 5), IPush (VInt 5), IPush (VOp OEq), ICall, IRet] []
                `shouldBe` Right (VBool True)

        it "compares inequality" $ do
            exec [] [IPush (VInt 3), IPush (VInt 5), IPush (VOp ONotEq), ICall, IRet] []
                `shouldBe` Right (VBool True)

        it "compares less than" $ do
            exec [] [IPush (VInt 5), IPush (VInt 3), IPush (VOp OLess), ICall, IRet] []
                `shouldBe` Right (VBool True)

        it "compares greater than" $ do
            exec [] [IPush (VInt 3), IPush (VInt 5), IPush (VOp OGreater), ICall, IRet] []
                `shouldBe` Right (VBool True)

        it "compares less than or equal" $ do
            exec [] [IPush (VInt 5), IPush (VInt 5), IPush (VOp OLessEq), ICall, IRet] []
                `shouldBe` Right (VBool True)

        it "compares greater than or equal" $ do
            exec [] [IPush (VInt 5), IPush (VInt 5), IPush (VOp OGreaterEq), ICall, IRet] []
                `shouldBe` Right (VBool True)

    describe "VM - Boolean Operations" $ do
        it "computes logical AND" $ do
            exec [] [IPush (VBool False), IPush (VBool True), IPush (VOp OAnd), ICall, IRet] []
                `shouldBe` Right (VBool False)

        it "computes logical OR" $ do
            exec [] [IPush (VBool False), IPush (VBool True), IPush (VOp OOr), ICall, IRet] []
                `shouldBe` Right (VBool True)

        it "computes logical NOT" $ do
            exec [] [IPush (VBool True), IPush (VOp ONot), ICall, IRet] []
                `shouldBe` Right (VBool False)

    describe "VM - Char Operations" $ do
        it "treats chars as ASCII codes for arithmetic" $ do
            exec [] [IPush (VInt 1), IPush (VChar 'A'), IPush (VOp OAdd), ICall, IRet] []
                `shouldBe` Right (VInt 66)

        it "compares chars using ASCII order" $ do
            exec [] [IPush (VChar 'Z'), IPush (VChar 'A'), IPush (VOp OLessEq), ICall, IRet] []
                `shouldBe` Right (VBool True)

        it "compares chars against integers" $ do
            exec [] [IPush (VInt 65), IPush (VChar 'A'), IPush (VOp OEq), ICall, IRet] []
                `shouldBe` Right (VBool True)

    describe "VM - String/Char Concatenation" $ do
        it "concatenates two chars into a string" $ do
            exec [] [IPush (VChar 'b'), IPush (VChar 'a'), IPush (VOp OAdd), ICall, IRet] []
                `shouldBe` Right (VString (mkRuntimeString "ab"))

        it "concatenates string with char (append)" $ do
            exec [] [IPush (VChar '!'), IPush (VString (mkRuntimeString "hello")), IPush (VOp OAdd), ICall, IRet] []
                `shouldBe` Right (VString (mkRuntimeString "hello!"))

        it "concatenates char with string (prepend)" $ do
            exec [] [IPush (VString (mkRuntimeString "ello")), IPush (VChar 'h'), IPush (VOp OAdd), ICall, IRet] []
                `shouldBe` Right (VString (mkRuntimeString "hello"))

        it "concatenates empty string with char" $ do
            exec [] [IPush (VChar 'x'), IPush (VString (mkRuntimeString "")), IPush (VOp OAdd), ICall, IRet] []
                `shouldBe` Right (VString (mkRuntimeString "x"))

        it "concatenates two strings" $ do
            exec [] [IPush (VString (mkRuntimeString " world")), IPush (VString (mkRuntimeString "hello")), IPush (VOp OAdd), ICall, IRet] []
                `shouldBe` Right (VString (mkRuntimeString "hello world"))

        it "concatenates two empty strings" $ do
            exec [] [IPush (VString (mkRuntimeString "")), IPush (VString (mkRuntimeString "")), IPush (VOp OAdd), ICall, IRet] []
                `shouldBe` Right (VString (mkRuntimeString ""))

    describe "VM - IToString conversions" $ do
        it "converts lists into readable strings" $ do
            exec [] [IPush (VInt 1), IPush (VInt 2), IBuildList 2, IToString, IRet] []
                `shouldBe` Right (VString (mkRuntimeString "[1, 2]"))

        it "converts functions into placeholder strings" $ do
            case exec [] [IPush (VFunc ["x"] [IRet]), IToString, IRet] [] of
                Right (VString txt) -> runtimeContent txt `shouldContain` "<func"
                Right other -> expectationFailure $ "Expected VString, got " ++ show other
                Left err -> expectationFailure err

        it "converts pointers into their textual representation" $ do
            case execWithEnv Map.empty [] [IPush (VInt 4), IMalloc, IToString, IRet] [] of
                Right (VString ptrStr, _, _) -> runtimeContent ptrStr `shouldContain` "ptr@"
                Right other -> expectationFailure $ "Expected pointer string, got: " ++ show other
                Left err -> expectationFailure err

        it "converts VNothing into the literal 'nothing'" $ do
            exec [] [IPush VNothing, IToString, IRet] []
                `shouldBe` Right (VString (mkRuntimeString "nothing"))

    describe "VM - List construction" $ do
        it "builds a list from stack values" $ do
            exec [] [IPush (VInt 1), IPush (VInt 2), IBuildList 2, IRet] []
                `shouldBe` Right (VList (mkRuntimeList [VInt 1, VInt 2]))

        it "builds an empty list" $ do
            exec [] [IBuildList 0, IRet] []
                `shouldBe` Right (VList (mkRuntimeList []))

        it "fails when not enough values" $ do
            exec [] [IBuildList 1, IRet] []
                `shouldBe` Left "Runtime error: not enough values to build list"

    describe "VM - Index instruction" $ do
        it "extracts a character from a string" $ do
            exec [] [IPush (VString (mkRuntimeString "abcd")), IPush (VInt 2), IIndex, IRet] []
                `shouldBe` Right (VChar 'c')

        it "extracts an element from a list" $ do
            exec [] [IPush (VList (mkRuntimeList [VInt 1, VInt 2, VInt 3])), IPush (VInt 1), IIndex, IRet] []
                `shouldBe` Right (VInt 2)

        it "fails when index is out of bounds" $ do
            exec [] [IPush (VString (mkRuntimeString "hi")), IPush (VInt 5), IIndex, IRet] []
                `shouldBe` Left "Runtime error: index 5 out of bounds for string of length 2"

        it "fails when collection is not indexable" $ do
            exec [] [IPush (VInt 42), IPush (VInt 0), IIndex, IRet] []
                `shouldBe` Left "Runtime error: index operator expects a string or list"

    describe "VM - Length instruction" $ do
        it "computes string length" $ do
            exec [] [IPush (VString (mkRuntimeString "abc")), IGetLen, IRet] []
                `shouldBe` Right (VInt 3)

        it "computes list length" $ do
            exec [] [IPush (VList (mkRuntimeList [VInt 1, VInt 2, VInt 3, VInt 4])), IGetLen, IRet] []
                `shouldBe` Right (VInt 4)

        it "fails on unsupported value" $ do
            exec [] [IPush (VInt 5), IGetLen, IRet] [] `shouldBe` Left "Runtime error: len expects a string or list"

    describe "VM - ToString instruction" $ do
        it "converts integer to string" $ do
            exec [] [IPush (VInt 9), IToString, IRet] []
                `shouldBe` Right (VString (mkRuntimeString "9"))

        it "quotes string values" $ do
            exec [] [IPush (VString (mkRuntimeString "raw")), IToString, IRet] []
                `shouldBe` Right (VString (mkRuntimeString "\"raw\""))

    describe "VM - Print Instruction" $ do
        it "records values printed during execution" $ do
            let insts =
                    [ IPush (VInt 1)
                    , IPrint
                    , IPush (VInt 2)
                    , IPrint
                    , IPush (VInt 42)
                    , IRet
                    ]
            case execWithEnv Map.empty [] insts [] of
                Right (val, _, outputs) -> do
                    val `shouldBe` VInt 42
                    outputs `shouldBe` [VInt 1, VInt 2]
                Left err -> expectationFailure err

    describe "VM - Conditional Jump" $ do
        it "jumps when condition is false" $ do
            -- IPush false, jump 2 (skip IPush 99), then push 42 and return
            exec
                []
                [ IPush (VBool False)
                , IJumpIfFalse 2
                , IPush (VInt 99)
                , IRet
                , IPush (VInt 42)
                , IRet
                ]
                []
                `shouldBe` Right (VInt 42)

        it "does not jump when condition is true" $ do
            exec
                []
                [ IPush (VBool True)
                , IJumpIfFalse 2
                , IPush (VInt 99)
                , IRet
                , IPush (VInt 42)
                , IRet
                ]
                []
                `shouldBe` Right (VInt 99)

    describe "VM - Error Handling" $ do
        it "returns error on empty stack IRet" $ do
            exec [] [IRet] [] `shouldBe` Left "Runtime error: empty stack on IRet"

        it "returns value when no IRet instruction" $ do
            exec [] [IPush (VInt 1)] []
                `shouldBe` Right (VInt 1)

        it "returns error on invalid argument index" $ do
            exec [VInt 1] [IPushArg 5, IRet] []
                `shouldBe` Left "Runtime error: invalid argument index 5"

        it "returns error on negative argument index" $ do
            exec [VInt 1] [IPushArg (-1), IRet] []
                `shouldBe` Left "Runtime error: invalid argument index -1"

    describe "VM - Function Calls" $ do
        it "calls a simple function" $ do
            let func = VFunc [] [IPushArg 0, IPush (VInt 1), IPush (VOp OAdd), ICall, IRet]
            exec [] [IPush (VInt 5), IPush func, ICall, IRet] []
                `shouldBe` Right (VInt 6)

    describe "VM - Complex Expressions" $ do
        it "computes (2 + 3) * 4" $ do
            exec
                []
                [ IPush (VInt 3)
                , IPush (VInt 2)
                , IPush (VOp OAdd)
                , ICall
                , IPush (VInt 4)
                , IPush (VOp OMul)
                , ICall
                , IRet
                ]
                []
                `shouldBe` Right (VInt 20)

        it "computes nested comparison" $ do
            -- (5 > 3) && (10 < 20)
            exec
                []
                [ IPush (VInt 3)
                , IPush (VInt 5)
                , IPush (VOp OGreater)
                , ICall
                , IPush (VInt 20)
                , IPush (VInt 10)
                , IPush (VOp OLess)
                , ICall
                , IPush (VOp OAnd)
                , ICall
                , IRet
                ]
                []
                `shouldBe` Right (VBool True)

    describe "VM - Memory Operations" $ do
        it "allocates memory with malloc" $ do
            case execWithEnv Map.empty [] [IPush (VInt 100), IMalloc, IRet] [] of
                Right (VPointer ptr, _, _) -> do
                    isNullPtr ptr `shouldBe` False
                Right (val, _, _) -> expectationFailure $ "Expected pointer from IMalloc, got: " ++ show val
                Left err -> expectationFailure $ "Expected success, got: " ++ err

        it "reads from allocated memory" $ do
            case execWithEnv Map.empty [] [IPush (VInt 100), IMalloc, IPush (VInt 0), IMemRead, IRet] [] of
                Right (VInt val, _, _) -> do
                    val `shouldBe` 0 -- Uninitialized memory should be 0
                Right (val, _, _) -> expectationFailure $ "Expected integer from IMemRead, got: " ++ show val
                Left err -> expectationFailure $ "Expected success, got: " ++ err

        it "writes to allocated memory" $ do
            -- Allocate, save pointer, write value 42 at offset 0, then read it back
            -- Stack order for IMemWrite: val, offset, pointer (top to bottom)
            -- Stack order for IMemRead: offset, pointer (top to bottom)
            case execWithEnv
                Map.empty
                []
                [ IPush (VInt 100)
                , IMalloc
                , ISetVar "ptr" -- Allocate and save pointer
                , IPushVar "ptr"
                , IPush (VInt 0)
                , IPush (VInt 42)
                , IMemWrite -- Write 42 at offset 0
                , IPushVar "ptr"
                , IPush (VInt 0)
                , IMemRead -- Read from offset 0
                , IRet
                ]
                [] of
                Right (VInt val, _, _) -> do
                    val `shouldBe` 42
                Right (val, _, _) -> expectationFailure $ "Expected integer after IMemRead, got: " ++ show val
                Left err -> expectationFailure $ "Expected success, got: " ++ err

        it "gets memory block size" $ do
            case execWithEnv Map.empty [] [IPush (VInt 100), IMalloc, IMemSize, IRet] [] of
                Right (VInt size, _, _) -> do
                    size `shouldBe` 100
                Right (val, _, _) -> expectationFailure $ "Expected integer from IMemSize, got: " ++ show val
                Left err -> expectationFailure $ "Expected success, got: " ++ err

        it "frees allocated memory" $ do
            -- Free consumes the pointer, so we need to push something for IRet
            case execWithEnv Map.empty [] [IPush (VInt 100), IMalloc, IFree, IPush VNothing, IRet] [] of
                Right (val, _, _) -> do
                    val `shouldBe` VNothing
                Left err -> expectationFailure $ "Expected success, got: " ++ err

        it "fails on invalid memory read" $ do
            exec [] [IPush (VPointer (Pointer 99999)), IPush (VInt 0), IMemRead, IRet] []
                `shouldSatisfy` either (const True) (const False)

        it "fails on invalid memory write" $ do
            exec [] [IPush (VInt 42), IPush (VInt 0), IPush (VPointer (Pointer 99999)), IMemWrite, IRet] []
                `shouldSatisfy` either (const True) (const False)

        it "fails on invalid memory size" $ do
            exec [] [IPush (VPointer (Pointer 99999)), IMemSize, IRet] []
                `shouldSatisfy` either (const True) (const False)

    describe "VM - Variable Operations" $ do
        it "sets and gets a variable" $ do
            case execWithEnv Map.empty [] [IPush (VInt 42), ISetVar "x", IPushVar "x", IRet] [] of
                Right (VInt val, _, _) -> do
                    val `shouldBe` 42
                Right (val, _, _) -> expectationFailure $ "Expected VInt for variable 'x', got: " ++ show val
                Left err -> expectationFailure $ "Expected success, got: " ++ err

        it "updates an existing variable" $ do
            case execWithEnv Map.empty [] [IPush (VInt 10), ISetVar "x", IPush (VInt 20), ISetVar "x", IPushVar "x", IRet] [] of
                Right (VInt val, _, _) -> do
                    val `shouldBe` 20
                Right (val, _, _) -> expectationFailure $ "Expected VInt for variable 'x', got: " ++ show val
                Left err -> expectationFailure $ "Expected success, got: " ++ err

        it "fails on undefined variable" $ do
            exec [] [IPushVar "undefined", IRet] []
                `shouldBe` Left "Runtime error: undefined variable undefined"

        it "fails on ISetVar with empty stack" $ do
            exec [] [ISetVar "x", IRet] []
                `shouldBe` Left "Runtime error: ISetVar expects value on stack"

        it "coerces integer assignments when reusing a char variable" $ do
            case execWithEnv Map.empty [] [IPush (VChar 'A'), ISetVar "c", IPush (VInt 98), ISetVar "c", IPushVar "c", IRet] [] of
                Right (VChar ch, _, _) -> ch `shouldBe` 'b'
                Right (val, _, _) -> expectationFailure $ "Expected VChar 'b', got: " ++ show val
                Left err -> expectationFailure err

        it "returns the updated environment from execWithEnv" $ do
            case execWithEnv Map.empty [] [IPush (VInt 7), ISetVar "x", IPushVar "x", IRet] [] of
                Right (_, env', _) -> Map.lookup "x" env' `shouldBe` Just (VInt 7)
                Left err -> expectationFailure err

    describe "VM - Function Call Operations" $ do
        it "calls function with ICallFunc" $ do
            let func = VFunc [] [IPush (VInt 42), IRet]
                env = Map.fromList [("test", func)]
            case execWithEnv env [] [ICallFunc "test", IRet] [] of
                Right (VInt val, _, _) -> do
                    val `shouldBe` 42
                Right (val, _, _) -> expectationFailure $ "Expected VInt from function 'test', got: " ++ show val
                Left err -> expectationFailure $ "Expected success, got: " ++ err

        it "calls function with parameters using ICallFunc" $ do
            let func = VFunc ["x"] [IPushArg 0, IPush (VInt 1), IPush (VOp OAdd), ICall, IRet]
                env = Map.fromList [("inc", func)]
            case execWithEnv env [] [IPush (VInt 5), ICallFunc "inc", IRet] [] of
                Right (val, _, _) -> do
                    case val of
                        VInt v -> v `shouldBe` 6
                        _ -> expectationFailure $ "Expected VInt 6, got: " ++ show val
                Left err -> expectationFailure $ "Expected success, got: " ++ err

        it "fails on undefined function" $ do
            exec [] [ICallFunc "undefined", IRet] []
                `shouldBe` Left "Runtime error: undefined function undefined"

        it "fails when calling non-function value" $ do
            let env = Map.fromList [("x", VInt 42)]
            execWithEnv env [] [ICallFunc "x", IRet] []
                `shouldBe` Left "Runtime error: x is not a function"

        it "fails on insufficient arguments" $ do
            let func = VFunc ["x", "y"] [IPushArg 0, IRet]
                env = Map.fromList [("test", func)]
            execWithEnv env [] [IPush (VInt 1), ICallFunc "test", IRet] []
                `shouldBe` Left "Runtime error: not enough arguments for test"

        it "calls inline functions with arguments using ICall" $ do
            let inlineFunc =
                    VFunc
                        ["x"]
                        [ IPushArg 0
                        , IPush (VInt 2)
                        , IPush (VOp OAdd)
                        , ICall
                        , IRet
                        ]
            exec [] [IPush (VInt 5), IPush inlineFunc, ICall, IRet] []
                `shouldBe` Right (VInt 7)

        it "propagates outputs from nested inline calls" $ do
            let inlineFunc =
                    VFunc
                        ["v"]
                        [ IPushArg 0
                        , IPrint
                        , IPush (VInt 99)
                        , IRet
                        ]
            case execWithEnv Map.empty [] [IPush (VInt 3), IPush inlineFunc, ICall, IRet] [] of
                Right (VInt result, _, outputs) -> do
                    result `shouldBe` 99
                    outputs `shouldBe` [VInt 3]
                Right (val, _, outputs) ->
                    expectationFailure $ "Expected integer return with print outputs, got: " ++ show val ++ " / " ++ show outputs
                Left err -> expectationFailure err

        it "fails when inline function lacks arguments" $ do
            let inlineFunc = VFunc ["x"] [IPushArg 0, IRet]
            exec [] [IPush inlineFunc, ICall, IRet] []
                `shouldBe` Left "Runtime error: not enough arguments for function"

        it "fails when ICall sees non-callable value" $ do
            exec [] [IPush (VInt 1), ICall, IRet] []
                `shouldBe` Left "Runtime error: ICall expects VOp or VFunc on stack"

    describe "VM - Jump Operations" $ do
        it "performs unconditional jump" $ do
            exec [] [IJump 2, IPush (VInt 1), IPush (VInt 2), IPush (VInt 3), IRet] []
                `shouldBe` Right (VInt 3)

        it "jumps forward correctly" $ do
            exec [] [IPush (VInt 1), IJump 1, IPush (VInt 2), IPush (VInt 3), IRet] []
                `shouldBe` Right (VInt 3)

        it "handles IJumpIfFalse with VNothing" $ do
            exec [] [IPush VNothing, IJumpIfFalse 1, IPush (VInt 1), IPush (VInt 2), IRet] []
                `shouldBe` Right (VInt 2)

        it "fails on IJumpIfFalse with non-boolean" $ do
            exec [] [IPush (VInt 1), IJumpIfFalse 1, IRet] []
                `shouldBe` Left "Runtime error: expected boolean for IJumpIfFalse"

        it "skips the next instruction when condition is False" $ do
            exec [] [IPush (VBool False), IJumpIfFalse 1, IPush (VInt 1), IPush (VInt 2), IRet] []
                `shouldBe` Right (VInt 2)

    describe "VM - Debug Instructions" $ do
        it "ignores IDebugLoc instructions during execution" $ do
            exec [] [IDebugLoc 123, IPush (VInt 5), IRet] [] `shouldBe` Right (VInt 5)

    describe "VM - Float Operations" $ do
        it "adds two floats" $ do
            exec [] [IPush (VFloat 3.5), IPush (VFloat 2.5), IPush (VOp OAdd), ICall, IRet] []
                `shouldBe` Right (VFloat 6.0)

        it "multiplies int and float" $ do
            exec [] [IPush (VFloat 2.5), IPush (VInt 2), IPush (VOp OMul), ICall, IRet] []
                `shouldBe` Right (VFloat 5.0)

        it "compares float and int" $ do
            -- Push in reverse order: 3.5 first (becomes second operand), then 3 (first operand)
            -- So we compute: 3 < 3.5 = True
            exec [] [IPush (VFloat 3.5), IPush (VInt 3), IPush (VOp OLess), ICall, IRet] []
                `shouldBe` Right (VBool True)

    describe "VM - Edge Cases" $ do
        it "handles empty stack at end" $ do
            exec [] [] []
                `shouldBe` Right VNothing

        it "handles IPrint with empty stack" $ do
            exec [] [IPrint, IRet] []
                `shouldBe` Left "Runtime error: IPrint expects value on stack"

        it "handles IToString with empty stack" $ do
            exec [] [IToString, IRet] []
                `shouldBe` Left "Runtime error: toString expects value on stack"

        it "handles IGetLen with empty stack" $ do
            exec [] [IGetLen, IRet] []
                `shouldBe` Left "Runtime error: len expects a string or list"

        it "handles IIndex with empty stack" $ do
            exec [] [IIndex, IRet] []
                `shouldBe` Left "Runtime error: index operator expects an integer index"

        it "handles IBuildList with negative size" $ do
            exec [] [IBuildList (-1), IRet] []
                `shouldBe` Left "Runtime error: cannot build list with negative size"

        it "handles IMalloc with negative size" $ do
            exec [] [IPush (VInt (-1)), IMalloc, IRet] []
                `shouldSatisfy` either (const True) (const False)

        it "handles IFree with non-pointer" $ do
            exec [] [IPush (VInt 42), IFree, IRet] []
                `shouldBe` Left "Runtime error: IFree expects pointer on stack"

        it "handles IMemRead with wrong stack order" $ do
            -- When stack order is correct but pointer is invalid, we get "invalid pointer" error
            exec [] [IPush (VPointer (Pointer 1)), IPush (VInt 0), IMemRead, IRet] []
                `shouldBe` Left "Runtime error: invalid pointer: 1"

        it "handles IMemWrite with wrong stack order" $ do
            exec [] [IPush (VInt 0), IPush (VInt 42), IPush (VPointer (Pointer 1)), IMemWrite, IRet] []
                `shouldBe` Left "Runtime error: IMemWrite expects pointer, offset and value on stack"

        it "handles IMemSize with non-pointer" $ do
            exec [] [IPush (VInt 42), IMemSize, IRet] []
                `shouldBe` Left "Runtime error: IMemSize expects pointer on stack"

    describe "VM - String Operations Edge Cases" $ do
        it "handles string division by zero" $ do
            exec [] [IPush (VInt 0), IPush (VString (mkRuntimeString "test")), IPush (VOp ODiv), ICall, IRet] []
                `shouldBe` Left "Runtime error: division by zero or negative divisor for string"

        it "handles string division by negative" $ do
            exec [] [IPush (VInt (-1)), IPush (VString (mkRuntimeString "test")), IPush (VOp ODiv), ICall, IRet] []
                `shouldBe` Left "Runtime error: division by zero or negative divisor for string"

        it "handles string multiplication by negative" $ do
            exec [] [IPush (VInt (-1)), IPush (VString (mkRuntimeString "test")), IPush (VOp OMul), ICall, IRet] []
                `shouldBe` Left "Runtime error: cannot multiply string by negative integer"

    describe "VM - List Operations Edge Cases" $ do
        it "handles empty list indexing" $ do
            exec [] [IPush (VList (mkRuntimeList [])), IPush (VInt 0), IIndex, IRet] []
                `shouldBe` Left "Runtime error: index 0 out of bounds for list of length 0"

        it "handles negative list index" $ do
            exec [] [IPush (VList (mkRuntimeList [VInt 1, VInt 2])), IPush (VInt (-1)), IIndex, IRet] []
                `shouldBe` Left "Runtime error: negative index -1"

        it "handles negative string index" $ do
            exec [] [IPush (VString (mkRuntimeString "hi")), IPush (VInt (-1)), IIndex, IRet] []
                `shouldBe` Left "Runtime error: negative index -1"

    describe "VM - Operator Edge Cases" $ do
        it "handles invalid operator operands" $ do
            exec [] [IPush (VString (mkRuntimeString "test")), IPush (VString (mkRuntimeString "test")), IPush (VOp OMul), ICall, IRet] []
                `shouldBe` Left "Runtime error: invalid operands for operator"

        it "handles OAnd with non-boolean" $ do
            exec [] [IPush (VInt 1), IPush (VInt 2), IPush (VOp OAnd), ICall, IRet] []
                `shouldBe` Left "Runtime error: invalid operands for operator"

        it "handles OOr with non-boolean" $ do
            exec [] [IPush (VInt 1), IPush (VInt 2), IPush (VOp OOr), ICall, IRet] []
                `shouldBe` Left "Runtime error: invalid operands for operator"

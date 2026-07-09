{-
-- EPITECH PROJECT, 2025
-- GLaDOS
-- File description:
-- CompilerSpec - Tests for the Compiler module
-- See TEST_DOCUMENTATION.md for detailed test purpose
-}

module CompilerSpec (spec) where

import           Data.List         (isPrefixOf)
import qualified Data.Map.Strict   as M
import           Test.Hspec

import           AST               (CompoundOp (..), Expr (..), Function (..),
                                    Operator (..), Param (..), Stmt (..),
                                    StringPart (..), Type (..), UnaryOp (..))
import           Compiler.Compiler (CompileEnv (..), CompileError (..),
                                    VarInfo (..), _enterScope, _exitScope,
                                    _lookupFunc, astOpToVMOp, compile,
                                    compileExprVM, compileFunction,
                                    compileFunctionVM, compileProgram,
                                    compileStmtVM, compoundOpToOperator,
                                    defineFunc, defineVar, emptyEnv,
                                    getFuncArity, getFuncInsts)
import           Util.String       (mkRuntimeString)
import qualified VM.Type           as VM
import           VM.Type           (Instruction (..), Value (..))

spec :: Spec
spec = do
    describe "Compiler - Expression Compilation" $ do
        it "compiles integer literal" $ do
            compile (EInt 42) `shouldBe` Right [IPush (VInt 42)]

        it "compiles float literal (converted to int)" $ do
            compile (EFloat 3.14) `shouldBe` Right [IPush (VInt 3)]

        it "compiles character literal" $ do
            compile (EChar 'A') `shouldBe` Right [IPush (VInt 65)]

        it "compiles empty string" $ do
            compile (EString "") `shouldBe` Right [IPush (VInt 0)]

        it "compiles string (first char)" $ do
            compile (EString "Hello") `shouldBe` Right [IPush (VInt 72)]

        it "compiles list literal" $ do
            compile (EList [EInt 1, EInt 2])
                `shouldBe` Right [IPush (VInt 1), IPush (VInt 2), IBuildList 2]

    describe "Compiler - Binary Operations" $ do
        it "compiles addition" $ do
            let expr = EBinOp OAdd (EInt 1) (EInt 2)
            compile expr
                `shouldBe` Right
                    [ IPush (VInt 2)
                    , IPush (VInt 1)
                    , IPush (VOp VM.OAdd)
                    , ICall
                    ]

        it "compiles subtraction" $ do
            let expr = EBinOp OSub (EInt 5) (EInt 3)
            compile expr
                `shouldBe` Right
                    [ IPush (VInt 3)
                    , IPush (VInt 5)
                    , IPush (VOp VM.OSub)
                    , ICall
                    ]

        it "compiles multiplication" $ do
            let expr = EBinOp OMul (EInt 4) (EInt 5)
            compile expr
                `shouldBe` Right
                    [ IPush (VInt 5)
                    , IPush (VInt 4)
                    , IPush (VOp VM.OMul)
                    , ICall
                    ]

        it "compiles division" $ do
            let expr = EBinOp ODiv (EInt 10) (EInt 2)
            compile expr
                `shouldBe` Right
                    [ IPush (VInt 2)
                    , IPush (VInt 10)
                    , IPush (VOp VM.ODiv)
                    , ICall
                    ]

        it "compiles modulo" $ do
            let expr = EBinOp OMod (EInt 7) (EInt 3)
            compile expr
                `shouldBe` Right
                    [ IPush (VInt 3)
                    , IPush (VInt 7)
                    , IPush (VOp VM.OMod)
                    , ICall
                    ]

        it "compiles comparison operators" $ do
            let expr = EBinOp OEq (EInt 1) (EInt 1)
            compile expr
                `shouldBe` Right
                    [ IPush (VInt 1)
                    , IPush (VInt 1)
                    , IPush (VOp VM.OEq)
                    , ICall
                    ]

        it "compiles nested operations" $ do
            -- (1 + 2) * 3
            let expr = EBinOp OMul (EBinOp OAdd (EInt 1) (EInt 2)) (EInt 3)
            compile expr
                `shouldBe` Right
                    [ IPush (VInt 3)
                    , IPush (VInt 2)
                    , IPush (VInt 1)
                    , IPush (VOp VM.OAdd)
                    , ICall
                    , IPush (VOp VM.OMul)
                    , ICall
                    ]

    describe "Compiler - Unary Operations" $ do
        it "compiles negation" $ do
            let expr = EUnaryOp UNeg (EInt 5)
            compile expr
                `shouldBe` Right
                    [ IPush (VInt 0)
                    , IPush (VInt 5)
                    , IPush (VOp VM.OSub)
                    , ICall
                    ]

        it "compiles logical not" $ do
            let expr = EUnaryOp UNot (EInt 1)
            compile expr
                `shouldBe` Right
                    [ IPush (VInt 1)
                    , IPush (VOp VM.ONot)
                    , ICall
                    ]

        it "rejects post-increment in high-level compiler" $ do
            compile (EUnaryOp (UPostInc 1) (EInt 0))
                `shouldBe` Left (CompileError "Post-increment not yet supported")

        it "rejects post-decrement in high-level compiler" $ do
            compile (EUnaryOp (UPostDec 1) (EInt 0))
                `shouldBe` Left (CompileError "Post-decrement not yet supported")

    describe "Compiler - Error Handling" $ do
        it "returns error for undefined variable" $ do
            compile (EVar "undefined")
                `shouldBe` Left (UndefinedVariable "undefined")

        it "returns error for function call (not implemented)" $ do
            compile (ECall "myFunc" [EInt 1])
                `shouldBe` Left (UndefinedFunction "myFunc")

    describe "Compiler - Variable Resolution" $ do
        it "loads function arguments when referenced" $ do
            let func =
                    Function
                        { fName = "identity"
                        , fParams = [Param TInt "value"]
                        , fRetType = TInt
                        , fBody = [SExpr (EVar "value")]
                        }
            case compileFunction emptyEnv func of
                Right (insts, _) ->
                    insts `shouldBe` [IPushArg 0, IPush VNothing, IRet]
                Left err -> expectationFailure $ show err

        it "fails when referencing local variables" $ do
            let func =
                    Function
                        { fName = "badLocal"
                        , fParams = []
                        , fRetType = TInt
                        , fBody =
                            [ SAssign TInt "tmp" (EInt 1)
                            , SExpr (EVar "tmp")
                            ]
                        }
            compileFunction emptyEnv func
                `shouldBe` Left (CompileError "Local variable access not yet implemented: tmp")

    describe "Compiler - Function Compilation" $ do
        it "compiles empty function" $ do
            let func =
                    Function
                        { fName = "empty"
                        , fParams = []
                        , fRetType = TNothing
                        , fBody = []
                        }
            case compileFunction emptyEnv func of
                Right (insts, _) -> insts `shouldBe` [IPush VNothing, IRet]
                Left err         -> expectationFailure $ show err

        it "compiles function with return" $ do
            let func =
                    Function
                        { fName = "returnFive"
                        , fParams = []
                        , fRetType = TInt
                        , fBody = [SPush (EInt 5), SStop]
                        }
            case compileFunction emptyEnv func of
                Right (insts, _) -> insts `shouldBe` [IPush (VInt 5), IRet]
                Left err         -> expectationFailure $ show err

    describe "Compiler - Program Compilation" $ do
        it "compiles empty program" $ do
            compileProgram [] `shouldBe` Right (emptyEnv, [])

        it "compiles single function program" $ do
            let func =
                    Function
                        { fName = "main"
                        , fParams = []
                        , fRetType = TInt
                        , fBody = [SPush (EInt 0), SStop]
                        }
            case compileProgram [func] of
                Right (_, funcs) -> length funcs `shouldBe` 1
                Left err         -> expectationFailure $ show err

    describe "VM Compiler - Binary Operation Ordering" $ do
        it "pushes right operand before left for subtraction" $ do
            let expr = EBinOp OSub (EInt 5) (EInt 3)
            compileExprVM expr
                `shouldBe` [ IPush (VInt 3)
                           , IPush (VInt 5)
                           , IPush (VOp VM.OSub)
                           , ICall
                           ]

        it "pushes right operand before left for comparisons" $ do
            let expr = EBinOp OLessEq (EVar "letter") (EChar 'Z')
            compileExprVM expr
                `shouldBe` [ IPush (VChar 'Z')
                           , IPushVar "letter"
                           , IPush (VOp VM.OLessEq)
                           , ICall
                           ]

    describe "VM Compiler - List Literals" $ do
        it "builds list preserving order" $ do
            compileExprVM (EList [EInt 1, EInt 2, EInt 3])
                `shouldBe` [ IPush (VInt 1)
                           , IPush (VInt 2)
                           , IPush (VInt 3)
                           , IBuildList 3
                           ]

    describe "VM Compiler - Show Statement" $ do
        it "appends print instruction after expression" $ do
            compileStmtVM (SShow (EInt 7))
                `shouldBe` [ IPush (VInt 7)
                           , IPrint
                           ]

    describe "VM Compiler - Postfix Updates" $ do
        it "compiles simple post-increment" $ do
            compileExprVM (EUnaryOp (UPostInc 1) (EVar "x"))
                `shouldBe` [ IPush (VInt 1)
                           , IPushVar "x"
                           , IPush (VOp VM.OAdd)
                           , ICall
                           , ISetVar "x"
                           , IPushVar "x"
                           ]

        it "compiles multi post-decrement" $ do
            compileExprVM (EUnaryOp (UPostDec 2) (EVar "y"))
                `shouldBe` [ IPush (VInt 2)
                           , IPushVar "y"
                           , IPush (VOp VM.OSub)
                           , ICall
                           , ISetVar "y"
                           , IPushVar "y"
                           ]

    describe "Compiler - Bool Literal" $ do
        it "compiles boolean true" $ do
            compile (EBool True) `shouldBe` Right [IPush (VBool True)]

        it "compiles boolean false" $ do
            compile (EBool False) `shouldBe` Right [IPush (VBool False)]

    describe "Compiler - Float Literals" $ do
        it "compiles float 0.5 to int 0" $ do
            compile (EFloat 0.5) `shouldBe` Right [IPush (VInt 0)]

        it "compiles float 9.99 to int 9" $ do
            compile (EFloat 9.99) `shouldBe` Right [IPush (VInt 9)]

        it "compiles negative float -3.7 to int -3" $ do
            compile (EFloat (-3.7)) `shouldBe` Right [IPush (VInt (-3))]

    describe "Compiler - All Comparison Operators" $ do
        it "compiles OLess" $ do
            let expr = EBinOp OLess (EInt 1) (EInt 2)
            compile expr
                `shouldBe` Right
                    [ IPush (VInt 2)
                    , IPush (VInt 1)
                    , IPush (VOp VM.OLess)
                    , ICall
                    ]

        it "compiles OGreater" $ do
            let expr = EBinOp OGreater (EInt 5) (EInt 3)
            compile expr
                `shouldBe` Right
                    [ IPush (VInt 3)
                    , IPush (VInt 5)
                    , IPush (VOp VM.OGreater)
                    , ICall
                    ]

        it "compiles OLessEq" $ do
            let expr = EBinOp OLessEq (EInt 5) (EInt 5)
            compile expr
                `shouldBe` Right
                    [ IPush (VInt 5)
                    , IPush (VInt 5)
                    , IPush (VOp VM.OLessEq)
                    , ICall
                    ]

        it "compiles OGreaterEq" $ do
            let expr = EBinOp OGreaterEq (EInt 10) (EInt 5)
            compile expr
                `shouldBe` Right
                    [ IPush (VInt 5)
                    , IPush (VInt 10)
                    , IPush (VOp VM.OGreaterEq)
                    , ICall
                    ]

        it "compiles ONotEq" $ do
            let expr = EBinOp ONotEq (EInt 1) (EInt 2)
            compile expr
                `shouldBe` Right
                    [ IPush (VInt 2)
                    , IPush (VInt 1)
                    , IPush (VOp VM.ONotEq)
                    , ICall
                    ]

    describe "Compiler - Logical Operators" $ do
        it "compiles logical AND" $ do
            let expr = EBinOp OAnd (EBool True) (EBool False)
            compile expr
                `shouldBe` Right
                    [ IPush (VBool False)
                    , IPush (VBool True)
                    , IPush (VOp VM.OAnd)
                    , ICall
                    ]

        it "compiles logical OR" $ do
            let expr = EBinOp OOr (EBool False) (EBool True)
            compile expr
                `shouldBe` Right
                    [ IPush (VBool True)
                    , IPush (VBool False)
                    , IPush (VOp VM.OOr)
                    , ICall
                    ]

    describe "Compiler - Complex Nested Expressions" $ do
        it "compiles ((2 + 3) * (4 - 1))" $ do
            -- (2 + 3) * (4 - 1)
            let expr =
                    EBinOp
                        OMul
                        (EBinOp OAdd (EInt 2) (EInt 3))
                        (EBinOp OSub (EInt 4) (EInt 1))
            compile expr `shouldSatisfy` isRight

        it "compiles deeply nested expression" $ do
            -- ((1 + 2) + (3 + 4)) + 5
            let expr =
                    EBinOp
                        OAdd
                        ( EBinOp
                            OAdd
                            (EBinOp OAdd (EInt 1) (EInt 2))
                            (EBinOp OAdd (EInt 3) (EInt 4))
                        )
                        (EInt 5)
            compile expr `shouldSatisfy` isRight

    describe "Compiler - Unary Operators Edge Cases" $ do
        it "compiles negation of zero" $ do
            let expr = EUnaryOp UNeg (EInt 0)
            compile expr
                `shouldBe` Right
                    [ IPush (VInt 0)
                    , IPush (VInt 0)
                    , IPush (VOp VM.OSub)
                    , ICall
                    ]

        it "compiles double negation" $ do
            let expr = EUnaryOp UNeg (EUnaryOp UNeg (EInt 5))
            compile expr `shouldSatisfy` isRight

    describe "Compiler - Statements" $ do
        it "compiles SExpr statement" $ do
            case compileFunction emptyEnv (Function "test" [] TInt [SExpr (EInt 42)]) of
                Right (insts, _) -> insts `shouldSatisfy` (not . null)
                Left err         -> expectationFailure $ show err

        it "compiles SShow statement" $ do
            case compileFunction emptyEnv (Function "test" [] TInt [SShow (EInt 42)]) of
                Right (insts, _) -> insts `shouldSatisfy` (not . null)
                Left err         -> expectationFailure $ show err

        it "compiles SPush statement" $ do
            case compileFunction emptyEnv (Function "test" [] TInt [SPush (EInt 10)]) of
                Right (insts, _) -> insts `shouldSatisfy` (not . null)
                Left err         -> expectationFailure $ show err

    describe "Compiler - String Handling" $ do
        it "compiles empty string to 0" $ do
            compile (EString "") `shouldBe` Right [IPush (VInt 0)]

        it "compiles single character string" $ do
            compile (EString "A") `shouldBe` Right [IPush (VInt 65)]

        it "compiles multi-char string takes first char" $ do
            compile (EString "ABC") `shouldBe` Right [IPush (VInt 65)]

        it "compiles special char string" $ do
            compile (EString "!") `shouldBe` Right [IPush (VInt 33)]

    describe "Compiler - Character Handling" $ do
        it "compiles char 'a'" $ do
            compile (EChar 'a') `shouldBe` Right [IPush (VInt 97)]

        it "compiles char '0'" $ do
            compile (EChar '0') `shouldBe` Right [IPush (VInt 48)]

        it "compiles char space" $ do
            compile (EChar ' ') `shouldBe` Right [IPush (VInt 32)]

    describe "Compiler - Function with Multiple Statements" $ do
        it "compiles function with two statements" $ do
            let func =
                    Function
                        { fName = "multi"
                        , fParams = []
                        , fRetType = TInt
                        , fBody = [SPush (EInt 1), SPush (EInt 2)]
                        }
            case compileFunction emptyEnv func of
                Right (insts, _) -> insts `shouldSatisfy` (\x -> length x >= 2)
                Left err         -> expectationFailure $ show err

    describe "Compiler - Multiple Function Program" $ do
        it "compiles program with two functions" $ do
            let func1 = Function "f1" [] TInt [SPush (EInt 1)]
                func2 = Function "f2" [] TInt [SPush (EInt 2)]
            case compileProgram [func1, func2] of
                Right (_, funcs) -> length funcs `shouldBe` 2
                Left err         -> expectationFailure $ show err

    describe "Compiler - Error Cases" $ do
        it "returns error for undefined variable in expression" $ do
            compile (EVar "x") `shouldSatisfy` isLeft

        it "returns error for undefined function call" $ do
            compile (ECall "unknown" []) `shouldSatisfy` isLeft

        it "compiles list literal with IBuildList" $ do
            compile (EList [EInt 1, EInt 2])
                `shouldBe` Right [IPush (VInt 1), IPush (VInt 2), IBuildList 2]

    describe "Compiler - Environment Management" $ do
        it "defineVar adds variable to environment" $ do
            let env = emptyEnv
                info = LocalVar 0
                env' = defineVar "x" info env
            env' `shouldNotBe` env

        it "defineFunc adds function to environment" $ do
            let env = emptyEnv
                env' = defineFunc "myFunc" [IPush (VInt 42)] 0 env
            env' `shouldNotBe` env

        it "multiple defineVar calls add multiple variables" $ do
            let env = emptyEnv
                env1 = defineVar "x" (LocalVar 0) env
                env2 = defineVar "y" (LocalVar 1) env1
            env2 `shouldNotBe` env1

        it "defineFunc overwrites previous function with same name" $ do
            let env = emptyEnv
                env1 = defineFunc "f" [IPush (VInt 1)] 0 env
                env2 = defineFunc "f" [IPush (VInt 2)] 0 env1
            env2 `shouldNotBe` env1

        it "defineVar creates a scope when envVars is empty" $ do
            let env = emptyEnv{envVars = []}
                env' = defineVar "lonely" (LocalVar 42) env
            case envVars env' of
                scope : _ -> M.lookup "lonely" scope `shouldBe` Just (LocalVar 42)
                [] -> expectationFailure "expected a new scope to be created"

        it "_enterScope resets envNextLocal" $ do
            let env = emptyEnv{envNextLocal = 5}
                env' = _enterScope env
            envNextLocal env' `shouldBe` 0

    describe "Compiler - Scope Management" $ do
        it "_enterScope creates new scope" $ do
            let env = emptyEnv
                env' = _enterScope env
            env' `shouldNotBe` env

        it "_exitScope removes scope" $ do
            let env = emptyEnv
                env1 = _enterScope env
                env2 = _exitScope env1
            env2 `shouldBe` env

        it "_exitScope returns empty vars when exiting scope" $ do
            let env = emptyEnv
                env' = _exitScope env
            envVars env' `shouldBe` []

        it "_lookupFunc finds defined function" $ do
            let env = emptyEnv
                env' = defineFunc "test" [IPush (VInt 5)] 0 env
            case _lookupFunc "test" env' of
                Just _  -> return ()
                Nothing -> expectationFailure "Function not found"

        it "_lookupFunc returns Nothing for undefined function" $ do
            let env = emptyEnv
            _lookupFunc "nonexistent" env `shouldBe` Nothing

        it "multiple scope operations work correctly" $ do
            let env = emptyEnv
                env1 = _enterScope env
                env2 = defineVar "x" (LocalVar 0) env1
                env3 = _exitScope env2
            env3 `shouldBe` env

    describe "VM Compiler - Loop constructs" $ do
        it "compiles loop-while with break and continue" $ do
            let stmt = SLoopWhile (EBool True) [SSkip, SStop]
                instrs = compileStmtVM stmt
            instrs `shouldSatisfy` containsInstr isJumpIfFalse
            instrs `shouldSatisfy` containsInstr isJumpInstr

        it "compiles loop-for with increment" $ do
            let stmt = SLoopFor "i" (EInt 0) (EInt 1) [SShow (EVar "i"), SStop]
                instrs = compileStmtVM stmt
            instrs `shouldSatisfy` containsInstr (isSetVar "i")
            instrs `shouldSatisfy` containsInstr isJumpIfFalse

        it "compiles loop-for-each and computes length" $ do
            let stmt = SLoopForEach "ch" (EString "ab") [SShow (EVar "ch"), SSkip]
                instrs = compileStmtVM stmt
            instrs `shouldSatisfy` containsInstr (== IGetLen)

    describe "High-level compiler loops and statements" $ do
        it "compiles SLoopWhile at high level" $ do
            let func = Function "loop" [] TInt [SLoopWhile (EBool False) [SExpr (EInt 1)]]
            case compileFunction emptyEnv func of
                Right (insts, _) -> insts `shouldSatisfy` containsInstr isJumpIfFalse
                Left err -> expectationFailure $ show err

        it "compiles SLoopFor at high level" $ do
            let func = Function "forLoop" [] TInt [SLoopFor "i" (EInt 0) (EInt 1) [SPush (EInt 1)]]
            case compileFunction emptyEnv func of
                Right (insts, _) -> insts `shouldSatisfy` containsInstr (isSetVar "i")
                Left err -> expectationFailure $ show err

        it "compiles memory operations at high level" $ do
            let func = Function "mem" [] TInt [SFree (EInt 0), SMemWrite (EInt 0) (EInt 1) (EInt 2)]
            case compileFunction emptyEnv func of
                Right (insts, _) -> do
                    insts `shouldSatisfy` containsInstr (== IFree)
                    insts `shouldSatisfy` containsInstr (== IMemWrite)
                Left err -> expectationFailure $ show err

        it "rejects SSkip at high level" $ do
            let func = Function "skip" [] TInt [SSkip]
            compileFunction emptyEnv func `shouldSatisfy` isLeft

        it "rejects SLoopForEach at high level" $ do
            let func = Function "foreach" [] TInt [SLoopForEach "x" (EString "a") []]
            compileFunction emptyEnv func `shouldSatisfy` isLeft

    describe "High-level compiler expression handling" $ do
        it "fails on string interpolation" $ do
            case compile (EStringInterp [SPText "x"]) of
                Left (CompileError msg) -> msg `shouldContain` "String interpolation"
                other -> expectationFailure $ "Unexpected result: " ++ show other

        it "fails on post-increment" $ do
            compile (EUnaryOp (UPostInc 1) (EInt 1)) `shouldSatisfy` isLeft

        it "compiles malloc expression" $ do
            case compile (EMalloc (EInt 4)) of
                Right code -> code `shouldSatisfy` containsInstr (== IMalloc)
                Left err   -> expectationFailure $ show err

        it "compiles mem-read expression" $ do
            case compile (EMemRead (EInt 0) (EInt 1)) of
                Right code -> code `shouldSatisfy` containsInstr (== IMemRead)
                Left err   -> expectationFailure $ show err

        it "compiles mem-size expression" $ do
            case compile (EMemSize (EInt 0)) of
                Right code -> code `shouldSatisfy` containsInstr (== IMemSize)
                Left err   -> expectationFailure $ show err

    describe "Function lookup helpers" $ do
        it "exposes function instructions and arity" $ do
            let env = defineFunc "identity" [IPush (VInt 1)] 1 emptyEnv
            getFuncArity "identity" env `shouldBe` Just 1
            getFuncInsts "identity" env `shouldBe` Just [IPush (VInt 1)]

    describe "Compiler types Show/Eq" $ do
        it "VarInfo equality distinguishes constructors" $ do
            (LocalVar 0 /= ArgVar 0) `shouldBe` True

        it "shows CompileError" $ do
            show (UndefinedVariable "x") `shouldContain` "UndefinedVariable"

        it "showList for CompileError is non-empty" $ do
            showList [InvalidOperation "x"] "" `shouldContain` "InvalidOperation"

        it "shows CompileEnv" $ do
            show emptyEnv `shouldContain` "CompileEnv"

        it "showList for CompileEnv mentions brackets" $ do
            showList [emptyEnv] "" `shouldSatisfy` ("[" `isPrefixOf`)

        it "shows VarInfo" $ do
            show (LocalVar 5) `shouldContain` "LocalVar"

        it "showList for VarInfo mentions list" $ do
            showList [ArgVar 1] "" `shouldBe` "[ArgVar 1]"

        it "CompileEnv equality detects differences" $ do
            let env1 = emptyEnv
                env2 = defineVar "x" (LocalVar 0) env1
            (env1 /= env2) `shouldBe` True

    describe "Compiler - If Statement Compilation" $ do
        it "compiles simple if without else" $ do
            let ifStmt =
                    SIf
                        (EBool True)
                        [SPush (EInt 1)]
                        []
                        Nothing
                func = Function "test" [] TInt [ifStmt]
            case compileFunction emptyEnv func of
                Right (insts, _) -> insts `shouldSatisfy` (not . null)
                Left err         -> expectationFailure $ show err

        it "compiles if with else block" $ do
            let ifStmt =
                    SIf
                        (EBool True)
                        [SPush (EInt 1)]
                        []
                        (Just [SPush (EInt 2)])
                func = Function "test" [] TInt [ifStmt]
            case compileFunction emptyEnv func of
                Right (insts, _) -> insts `shouldSatisfy` (not . null)
                Left err         -> expectationFailure $ show err

        it "compiles if with elif chain" $ do
            let ifStmt =
                    SIf
                        (EBool True)
                        [SPush (EInt 1)]
                        [(EBool False, [SPush (EInt 2)])]
                        Nothing
                func = Function "test" [] TInt [ifStmt]
            case compileFunction emptyEnv func of
                Right (insts, _) -> insts `shouldSatisfy` (not . null)
                Left err         -> expectationFailure $ show err

        it "compiles if with multiple elif and else" $ do
            let ifStmt =
                    SIf
                        (EBool True)
                        [SPush (EInt 1)]
                        [ (EBool False, [SPush (EInt 2)])
                        , (EBool False, [SPush (EInt 3)])
                        ]
                        (Just [SPush (EInt 4)])
                func = Function "test" [] TInt [ifStmt]
            case compileFunction emptyEnv func of
                Right (insts, _) -> insts `shouldSatisfy` (\x -> length x > 5)
                Left err         -> expectationFailure $ show err

    describe "Compiler - For Loop Compilation" $ do
        it "compiles simple for loop" $ do
            let forLoop =
                    SLoopFor "i" (EInt 0) (EInt 10) [SPush (EInt 1)]
                func = Function "test" [] TInt [forLoop]
            case compileFunction emptyEnv func of
                Right (insts, _) -> insts `shouldSatisfy` (not . null)
                Left err         -> expectationFailure $ show err

        it "compiles for loop with multiple statements in body" $ do
            let forLoop =
                    SLoopFor
                        "i"
                        (EInt 0)
                        (EInt 5)
                        [SPush (EInt 1), SPush (EInt 2)]
                func = Function "test" [] TInt [forLoop]
            case compileFunction emptyEnv func of
                Right (insts, _) -> insts `shouldSatisfy` (not . null)
                Left err         -> expectationFailure $ show err

        it "compiles nested for loops" $ do
            let innerLoop = SLoopFor "j" (EInt 0) (EInt 3) [SPush (EInt 1)]
                outerLoop = SLoopFor "i" (EInt 0) (EInt 5) [innerLoop]
                func = Function "test" [] TInt [outerLoop]
            case compileFunction emptyEnv func of
                Right (insts, _) -> insts `shouldSatisfy` (not . null)
                Left err         -> expectationFailure $ show err

    describe "Compiler - While Loop Compilation" $ do
        it "compiles simple while loop" $ do
            let whileLoop = SLoopWhile (EBool True) [SPush (EInt 1)]
                func = Function "test" [] TInt [whileLoop]
            case compileFunction emptyEnv func of
                Right (insts, _) -> insts `shouldSatisfy` (not . null)
                Left err         -> expectationFailure $ show err

        it "compiles while loop with variable condition" $ do
            let whileLoop = SLoopWhile (EBool False) [SPush (EInt 1)]
                func = Function "test" [] TInt [whileLoop]
            case compileFunction emptyEnv func of
                Right (insts, _) -> insts `shouldSatisfy` (not . null)
                Left err         -> expectationFailure $ show err

    describe "Compiler - Mixed Statement Compilation" $ do
        it "compiles assignment and expression" $ do
            let func =
                    Function
                        "test"
                        []
                        TInt
                        [SAssign TInt "x" (EInt 5), SExpr (EInt 10)]
            case compileFunction emptyEnv func of
                Right (insts, _) -> insts `shouldSatisfy` (not . null)
                Left err         -> expectationFailure $ show err

        it "compiles if followed by loop" $ do
            let ifStmt = SIf (EBool True) [SPush (EInt 1)] [] Nothing
                loopStmt = SLoopWhile (EBool False) [SPush (EInt 2)]
                func = Function "test" [] TInt [ifStmt, loopStmt]
            case compileFunction emptyEnv func of
                Right (insts, _) -> insts `shouldSatisfy` (not . null)
                Left err         -> expectationFailure $ show err

    describe "Compiler - Jump Instructions" $ do
        it "generates IJumpIfFalse in if statements" $ do
            let ifStmt = SIf (EBool True) [SPush (EInt 1)] [] Nothing
                func = Function "test" [] TInt [ifStmt]
            case compileFunction emptyEnv func of
                Right (insts, _) ->
                    insts `shouldSatisfy` (any isJumpIfFalse)
                Left err -> expectationFailure $ show err

        it "generates IJump for if-else branching" $ do
            let ifStmt = SIf (EBool True) [SPush (EInt 1)] [] (Just [SPush (EInt 2)])
                func = Function "test" [] TInt [ifStmt]
            case compileFunction emptyEnv func of
                Right (insts, _) ->
                    insts `shouldSatisfy` (any isJump)
                Left err -> expectationFailure $ show err

    describe "VM Compiler - Expression Compilation" $ do
        it "compiles EInt to IPush VInt" $ do
            compileExprVM (EInt 42) `shouldBe` [IPush (VInt 42)]

        it "compiles EBool to IPush VBool" $ do
            compileExprVM (EBool True) `shouldBe` [IPush (VBool True)]

        it "compiles EFloat to IPush VFloat" $ do
            let result = compileExprVM (EFloat 3.14)
            result `shouldSatisfy` (not . null)

        it "compiles EChar to IPush VChar" $ do
            compileExprVM (EChar 'a') `shouldBe` [IPush (VChar 'a')]

        it "compiles EString to IPush VString" $ do
            compileExprVM (EString "hello") `shouldBe` [IPush (VString (mkRuntimeString "hello"))]

        it "compiles EStringInterp with expressions" $ do
            compileExprVM (EStringInterp [SPText "hi ", SPExpr (EVar "name")])
                `shouldBe` [ IPushVar "name"
                           , IToString
                           , IPush (VString (mkRuntimeString "hi "))
                           , IPush (VOp OAdd)
                           , ICall
                           ]

        it "compiles EVar to IPushVar" $ do
            compileExprVM (EVar "x") `shouldBe` [IPushVar "x"]

        it "compiles EList with elements" $ do
            let result = compileExprVM (EList [EInt 1, EInt 2])
            result `shouldSatisfy` (not . null)

        it "compiles EBinOp addition" $ do
            let result = compileExprVM (EBinOp OAdd (EInt 1) (EInt 2))
            result `shouldSatisfy` (not . null)

        it "compiles EUnaryOp UNeg" $ do
            let result = compileExprVM (EUnaryOp UNeg (EInt 5))
            result `shouldSatisfy` (not . null)

        it "compiles EUnaryOp UNot" $ do
            let result = compileExprVM (EUnaryOp UNot (EBool True))
            result `shouldSatisfy` (not . null)

        it "compiles EMalloc expressions" $ do
            compileExprVM (EMalloc (EInt 8))
                `shouldBe` [IPush (VInt 8), IMalloc]

        it "compiles EMemRead expressions" $ do
            compileExprVM (EMemRead (EInt 1) (EInt 2))
                `shouldBe` [IPush (VInt 1), IPush (VInt 2), IMemRead]

        it "compiles EMemSize expressions" $ do
            compileExprVM (EMemSize (EInt 3))
                `shouldBe` [IPush (VInt 3), IMemSize]

        it "reduces unsupported postfix unary ops to operand compilation" $ do
            compileExprVM (EUnaryOp (UPostInc 1) (EInt 4))
                `shouldBe` compileExprVM (EInt 4)

        it "compiles string interpolation consisting only of empty text" $ do
            compileExprVM (EStringInterp [SPText ""])
                `shouldBe` [IPush (VString (mkRuntimeString ""))]

    describe "VM Compiler - Statement Compilation" $ do
        it "compiles SExpr" $ do
            let result = compileStmtVM (SExpr (EInt 42))
            result `shouldBe` [IPush (VInt 42)]

        it "compiles SPush with return" $ do
            let result = compileStmtVM (SPush (EInt 10))
            result `shouldSatisfy` (any isIRet)

        it "compiles SAssign" $ do
            let result = compileStmtVM (SAssign TInt "x" (EInt 5))
            result `shouldSatisfy` (any isISetVar)

        it "compiles SShow" $ do
            let result = compileStmtVM (SShow (EInt 42))
            result `shouldBe` [IPush (VInt 42), IPrint]

        it "compiles SStop to IRet" $ do
            compileStmtVM SStop `shouldBe` [IRet]

        it "compiles SSkip to empty" $ do
            compileStmtVM SSkip `shouldBe` []

        it "compiles stop inside while loop to break out" $ do
            let result = compileStmtVM (SLoopWhile (EBool True) [SStop])
            result
                `shouldBe` [ IPush (VBool True)
                           , IJumpIfFalse 2
                           , IJump 1
                           , IJump (-4)
                           ]

        it "compiles skip inside for loop to jump to increment" $ do
            let loop = SLoopFor "i" (EInt 0) (EInt 0) [SSkip]
            compileStmtVM loop
                `shouldBe` [ IPush (VInt 0)
                           , ISetVar "i"
                           , IPush (VInt 0)
                           , IPushVar "i"
                           , IPush (VOp OLessEq)
                           , ICall
                           , IJumpIfFalse 7
                           , IJump 0
                           , IPushVar "i"
                           , IPush (VInt 1)
                           , IPush (VOp OAdd)
                           , ICall
                           , ISetVar "i"
                           , IJump (-12)
                           ]

        it "compiles SLoopForEach to iterate over collection" $ do
            let instrs =
                    compileStmtVM
                        ( SLoopForEach
                            "ch"
                            (EVar "msg")
                            [SShow (EVar "ch")]
                        )
            instrs `shouldSatisfy` (\xs -> any (== IIndex) xs && any (== IGetLen) xs)

    describe "VM Compiler - Compound Assignment" $ do
        it "compiles SCompoundAssign with OpPlusEq" $ do
            let result = compileStmtVM (SCompoundAssign OpPlusEq "x" (EInt 1))
            result
                `shouldBe` [ IPush (VInt 1)
                           , IPushVar "x"
                           , IPush (VOp OAdd)
                           , ICall
                           , ISetVar "x"
                           ]

        it "compiles SCompoundAssign with OpMinusEq" $ do
            let result = compileStmtVM (SCompoundAssign OpMinusEq "x" (EInt 1))
            result
                `shouldBe` [ IPush (VInt 1)
                           , IPushVar "x"
                           , IPush (VOp OSub)
                           , ICall
                           , ISetVar "x"
                           ]

        it "compiles SCompoundAssign with OpMulEq" $ do
            let result = compileStmtVM (SCompoundAssign OpMulEq "x" (EInt 2))
            result
                `shouldBe` [ IPush (VInt 2)
                           , IPushVar "x"
                           , IPush (VOp OMul)
                           , ICall
                           , ISetVar "x"
                           ]

        it "compiles SCompoundAssign with OpDivEq" $ do
            let result = compileStmtVM (SCompoundAssign OpDivEq "x" (EInt 2))
            result
                `shouldBe` [ IPush (VInt 2)
                           , IPushVar "x"
                           , IPush (VOp ODiv)
                           , ICall
                           , ISetVar "x"
                           ]

        it "compiles SCompoundAssign with OpModEq" $ do
            let result = compileStmtVM (SCompoundAssign OpModEq "x" (EInt 2))
            result
                `shouldBe` [ IPush (VInt 2)
                           , IPushVar "x"
                           , IPush (VOp OMod)
                           , ICall
                           , ISetVar "x"
                           ]

        it "compiles compound assign with complex expression" $ do
            let expr = EBinOp OAdd (EInt 2) (EInt 3)
                result = compileStmtVM (SCompoundAssign OpPlusEq "x" expr)
            -- Should compile: expr (right + left), push var, push op, call, set var
            result
                `shouldSatisfy` ( \insts ->
                                    case insts of
                                        [IPush (VInt 3), IPush (VInt 2), IPush (VOp OAdd), ICall, IPushVar "x", IPush (VOp OAdd), ICall, ISetVar "x"] -> True
                                        _ -> False
                                )

        it "compiles compound assign with variable expression" $ do
            let result = compileStmtVM (SCompoundAssign OpMinusEq "x" (EVar "y"))
            result
                `shouldBe` [ IPushVar "y"
                           , IPushVar "x"
                           , IPush (VOp OSub)
                           , ICall
                           , ISetVar "x"
                           ]

        it "preserves instruction sequence for compound assignment" $ do
            let result = compileStmtVM (SCompoundAssign OpPlusEq "counter" (EInt 5))
            -- Check the sequence: value, variable, operator, call, set
            result
                `shouldSatisfy` ( \insts ->
                                    case insts of
                                        [IPush _, IPushVar v, IPush (VOp _), ICall, ISetVar v'] ->
                                            v == "counter" && v' == "counter"
                                        _ -> False
                                )

        it "compoundOpToOperator converts OpPlusEq to OAdd" $ do
            compoundOpToOperator OpPlusEq `shouldBe` OAdd

        it "compoundOpToOperator converts OpMinusEq to OSub" $ do
            compoundOpToOperator OpMinusEq `shouldBe` OSub

        it "compoundOpToOperator converts OpMulEq to OMul" $ do
            compoundOpToOperator OpMulEq `shouldBe` OMul

        it "compoundOpToOperator converts OpDivEq to ODiv" $ do
            compoundOpToOperator OpDivEq `shouldBe` ODiv

        it "compoundOpToOperator converts OpModEq to OMod" $ do
            compoundOpToOperator OpModEq `shouldBe` OMod

    describe "VM Compiler - Function Compilation" $ do
        it "compiles empty function" $ do
            let func = Function "test" [] TInt []
                result = compileFunctionVM func
            result `shouldSatisfy` (\v -> case v of VFunc _ _ -> True; _ -> False)

        it "compiles function with statements" $ do
            let func = Function "test" [] TInt [SPush (EInt 42)]
                result = compileFunctionVM func
            result `shouldSatisfy` (\v -> case v of VFunc _ insts -> not (null insts); _ -> False)

    describe "VM Compiler - Operator Conversion" $ do
        it "converts OAdd" $ do
            astOpToVMOp OAdd `shouldBe` VM.OAdd

        it "converts OSub" $ do
            astOpToVMOp OSub `shouldBe` VM.OSub

        it "converts OMul" $ do
            astOpToVMOp OMul `shouldBe` VM.OMul

        it "converts ODiv" $ do
            astOpToVMOp ODiv `shouldBe` VM.ODiv

        it "converts OMod" $ do
            astOpToVMOp OMod `shouldBe` VM.OMod

        it "converts OEq" $ do
            astOpToVMOp OEq `shouldBe` VM.OEq

        it "converts ONotEq" $ do
            astOpToVMOp ONotEq `shouldBe` VM.ONotEq

        it "converts OLess" $ do
            astOpToVMOp OLess `shouldBe` VM.OLess

        it "converts OLessEq" $ do
            astOpToVMOp OLessEq `shouldBe` VM.OLessEq

        it "converts OGreater" $ do
            astOpToVMOp OGreater `shouldBe` VM.OGreater

        it "converts OGreaterEq" $ do
            astOpToVMOp OGreaterEq `shouldBe` VM.OGreaterEq

        it "converts OAnd" $ do
            astOpToVMOp OAnd `shouldBe` VM.OAnd

        it "converts OOr" $ do
            astOpToVMOp OOr `shouldBe` VM.OOr

    describe "Compiler - Memory Operations" $ do
        it "compiles malloc expression" $ do
            compile (EMalloc (EInt 100))
                `shouldBe` Right [IPush (VInt 100), IMalloc]

        it "compiles memread expression" $ do
            compile (EMemRead (EInt 0) (EInt 5))
                `shouldBe` Right [IPush (VInt 0), IPush (VInt 5), IMemRead]

        it "compiles memsize expression" $ do
            compile (EMemSize (EInt 0))
                `shouldBe` Right [IPush (VInt 0), IMemSize]

        it "compiles free statement" $ do
            let instrs = compileStmtVM (SFree (EInt 0))
            instrs `shouldBe` [IPush (VInt 0), IFree]

        it "compiles memwrite statement" $ do
            let instrs = compileStmtVM (SMemWrite (EInt 0) (EInt 5) (EInt 42))
            instrs `shouldBe` [IPush (VInt 0), IPush (VInt 5), IPush (VInt 42), IMemWrite]

    describe "Compiler - Memory Statements (high level)" $ do
        it "emits IFree when compiling SFree" $ do
            let func = Function "freeer" [] TNothing [SFree (EMalloc (EInt 4))]
            case compileFunction emptyEnv func of
                Right (insts, _) -> insts `shouldSatisfy` elem IFree
                Left err         -> expectationFailure $ show err

        it "emits IMemWrite when compiling SMemWrite" $ do
            let func =
                    Function
                        "write"
                        []
                        TNothing
                        [SMemWrite (EInt 0) (EInt 1) (EInt 2)]
            case compileFunction emptyEnv func of
                Right (insts, _) -> insts `shouldSatisfy` elem IMemWrite
                Left err         -> expectationFailure $ show err

    describe "Compiler - Loop Statements (VM)" $ do
        it "compiles while loop with simple body" $ do
            let stmt = SLoopWhile (EInt 1) [SExpr (EInt 0)]
            let instrs = compileStmtVM stmt
            instrs `shouldSatisfy` (\xs -> not (null xs))

        it "while loop contains jump back instruction" $ do
            let stmt = SLoopWhile (EInt 1) [SExpr (EInt 0)]
            let instrs = compileStmtVM stmt
            any isJump instrs `shouldBe` True

        it "while loop contains condition jump" $ do
            let stmt = SLoopWhile (EInt 1) [SExpr (EInt 0)]
            let instrs = compileStmtVM stmt
            any isJumpIfFalse instrs `shouldBe` True

        it "compiles for loop with simple body" $ do
            let stmt = SLoopFor "i" (EInt 0) (EInt 10) [SExpr (EInt 0)]
            let instrs = compileStmtVM stmt
            instrs `shouldSatisfy` (\xs -> not (null xs))

        it "for loop has initialization code" $ do
            let stmt = SLoopFor "i" (EInt 1) (EInt 5) [SExpr (EInt 0)]
            let instrs = compileStmtVM stmt
            instrs `shouldSatisfy` (\xs -> length xs > 5)

        it "for loop contains jump back instruction" $ do
            let stmt = SLoopFor "i" (EInt 0) (EInt 10) [SExpr (EInt 0)]
            let instrs = compileStmtVM stmt
            any isJump instrs `shouldBe` True

        it "for loop contains condition jump" $ do
            let stmt = SLoopFor "i" (EInt 0) (EInt 10) [SExpr (EInt 0)]
            let instrs = compileStmtVM stmt
            any isJumpIfFalse instrs `shouldBe` True

        it "compiles while loop with empty body" $ do
            let stmt = SLoopWhile (EInt 1) []
            let instrs = compileStmtVM stmt
            instrs `shouldSatisfy` (\xs -> not (null xs))

        it "compiles for loop with multiple statements" $ do
            let stmt = SLoopFor "x" (EInt 0) (EInt 5) [SExpr (EInt 1), SExpr (EInt 2)]
            let instrs = compileStmtVM stmt
            instrs `shouldSatisfy` (\xs -> length xs > 10)

        it "compiles for loop with assignment in body" $ do
            let stmt = SLoopFor "i" (EInt 0) (EInt 10) [SAssign TInt "sum" (EInt 0)]
            let instrs = compileStmtVM stmt
            any isISetVar instrs `shouldBe` True

        it "while loop with condition check sets variable" $ do
            let stmt = SLoopWhile (EVar "flag") []
            let instrs = compileStmtVM stmt
            instrs `shouldSatisfy` (\xs -> not (null xs))

    describe "Compiler - Statement Compilation" $ do
        it "compiles show statement" $ do
            let instrs = compileStmtVM (SShow (EInt 42))
            last instrs `shouldBe` IPrint

        it "compiles stop statement" $ do
            let instrs = compileStmtVM SStop
            instrs `shouldBe` [IRet]

        it "compiles skip statement returns empty" $ do
            let instrs = compileStmtVM SSkip
            instrs `shouldBe` []

        it "compiles if statement with then branch" $ do
            let stmt = SIf (EInt 1) [SExpr (EInt 0)] [] Nothing
            let instrs = compileStmtVM stmt
            instrs `shouldSatisfy` (\xs -> not (null xs))

        it "if statement contains conditional jump" $ do
            let stmt = SIf (EInt 1) [SExpr (EInt 0)] [] Nothing
            let instrs = compileStmtVM stmt
            any isJumpIfFalse instrs `shouldBe` True

        it "if statement with else branch contains jump" $ do
            let stmt = SIf (EInt 1) [SExpr (EInt 1)] [] (Just [SExpr (EInt 2)])
            let instrs = compileStmtVM stmt
            any isJump instrs `shouldBe` True

        it "compiles expression statement" $ do
            let stmt = SExpr (EBinOp OAdd (EInt 1) (EInt 2))
            let instrs = compileStmtVM stmt
            instrs `shouldSatisfy` (\xs -> not (null xs))

        it "compiles assignment statement" $ do
            let stmt = SAssign TInt "x" (EInt 5)
            let instrs = compileStmtVM stmt
            any isISetVar instrs `shouldBe` True

        it "compiles compound assignment (+=)" $ do
            let stmt = SCompoundAssign OpPlusEq "x" (EInt 1)
            let instrs = compileStmtVM stmt
            any isISetVar instrs `shouldBe` True

        it "compiles compound assignment (-=)" $ do
            let stmt = SCompoundAssign OpMinusEq "x" (EInt 1)
            let instrs = compileStmtVM stmt
            any isISetVar instrs `shouldBe` True

        it "compiles compound assignment (*=)" $ do
            let stmt = SCompoundAssign OpMulEq "x" (EInt 2)
            let instrs = compileStmtVM stmt
            any isISetVar instrs `shouldBe` True

        it "compiles compound assignment (/=)" $ do
            let stmt = SCompoundAssign OpDivEq "x" (EInt 2)
            let instrs = compileStmtVM stmt
            any isISetVar instrs `shouldBe` True

        it "compiles compound assignment (%=)" $ do
            let stmt = SCompoundAssign OpModEq "x" (EInt 5)
            let instrs = compileStmtVM stmt
            any isISetVar instrs `shouldBe` True

    describe "Compiler - Unsupported Statements" $ do
        it "fails compiling skip statements in high-level compiler" $ do
            let func = Function "skip" [] TInt [SSkip]
            compileFunction emptyEnv func
                `shouldBe` Left (CompileError "Skip (continue) not yet supported")

        it "fails compiling for-each loops in high-level compiler" $ do
            let func =
                    Function
                        "foreach"
                        []
                        TInt
                        [SLoopForEach "ch" (EString "ab") []]
            compileFunction emptyEnv func
                `shouldBe` Left (CompileError "for-each loops are not supported in this compiler mode")

    describe "Compiler - Nested Loop Structures" $ do
        it "for loop with nested if statement" $ do
            let innerIf = SIf (EInt 1) [SExpr (EInt 0)] [] Nothing
            let stmt = SLoopFor "i" (EInt 0) (EInt 10) [innerIf]
            let instrs = compileStmtVM stmt
            any isJumpIfFalse instrs `shouldBe` True

        it "while loop with show statement" $ do
            let stmt = SLoopWhile (EInt 1) [SShow (EInt 42)]
            let instrs = compileStmtVM stmt
            any (\i -> case i of IPrint -> True; _ -> False) instrs `shouldBe` True

        it "for loop with multiple assignments" $ do
            let stmts = [SAssign TInt "a" (EInt 1), SAssign TInt "b" (EInt 2)]
            let stmt = SLoopFor "i" (EInt 0) (EInt 5) stmts
            let instrs = compileStmtVM stmt
            length (filter isISetVar instrs) `shouldBe` 4 -- a, b, i
        it "while loop with assignment statement" $ do
            let stmt = SLoopWhile (EInt 1) [SAssign TInt "x" (EInt 0)]
            let instrs = compileStmtVM stmt
            any isISetVar instrs `shouldBe` True

    describe "Compiler - Expression Combinations in Loops" $ do
        it "for loop starting from expression result" $ do
            let stmt = SLoopFor "i" (EBinOp OAdd (EInt 0) (EInt 1)) (EInt 10) []
            let instrs = compileStmtVM stmt
            instrs `shouldSatisfy` (\xs -> not (null xs))

        it "while loop with binary operation condition" $ do
            let cond = EBinOp OLess (EInt 0) (EInt 10)
            let stmt = SLoopWhile cond [SExpr (EInt 0)]
            let instrs = compileStmtVM stmt
            instrs `shouldSatisfy` (\xs -> not (null xs))

        it "for loop with complex end condition" $ do
            let stmt = SLoopFor "i" (EInt 0) (EBinOp OMul (EInt 5) (EInt 2)) []
            let instrs = compileStmtVM stmt
            instrs `shouldSatisfy` (\xs -> not (null xs))

    describe "Compiler - String and Character Expressions" $ do
        it "compiles string with special characters" $ do
            compile (EString "\n") `shouldSatisfy` isRight

        it "compiles empty string literal" $ do
            compile (EString "") `shouldBe` Right [IPush (VInt 0)]

        it "compiles single character" $ do
            compile (EChar 'x') `shouldBe` Right [IPush (VInt 120)]

        it "compiles null character" $ do
            compile (EChar '\0') `shouldBe` Right [IPush (VInt 0)]

    describe "Compiler - Complex Expression Trees" $ do
        it "deeply nested binary operations" $ do
            let expr =
                    EBinOp
                        OAdd
                        (EBinOp OMul (EInt 2) (EInt 3))
                        (EBinOp ODiv (EInt 8) (EInt 4))
            compile expr `shouldSatisfy` isRight

        it "unary negation of binary operation" $ do
            let expr = EUnaryOp UNeg (EBinOp OAdd (EInt 1) (EInt 2))
            compile expr `shouldSatisfy` isRight

        it "logical not of comparison" $ do
            let expr = EUnaryOp UNot (EBinOp OEq (EInt 1) (EInt 1))
            compile expr `shouldSatisfy` isRight

        it "binary operation with unary operands" $ do
            let expr = EBinOp OAdd (EUnaryOp UNeg (EInt 5)) (EInt 10)
            compile expr `shouldSatisfy` isRight

    describe "Compiler - List and Index Operations" $ do
        it "indexes into list" $ do
            let expr = EIndex (EList [EInt 1, EInt 2, EInt 3]) (EInt 0)
            compile expr `shouldSatisfy` isRight

        it "indexes with expression" $ do
            let expr = EIndex (EList [EInt 1]) (EBinOp OAdd (EInt 0) (EInt 1))
            compile expr `shouldSatisfy` isRight

        it "nested list indexing" $ do
            let expr = EIndex (EIndex (EList [EList [EInt 1]]) (EInt 0)) (EInt 0)
            compile expr `shouldSatisfy` isRight

    describe "Compiler - Control Flow Edge Cases" $ do
        it "if with empty then branch" $ do
            let stmt = SIf (EInt 1) [] [] Nothing
            let instrs = compileStmtVM stmt
            instrs `shouldSatisfy` (\xs -> not (null xs))

        it "if with empty else branch" $ do
            let stmt = SIf (EInt 1) [SExpr (EInt 0)] [] (Just [])
            let instrs = compileStmtVM stmt
            instrs `shouldSatisfy` (\xs -> not (null xs))

        it "for loop with zero iterations produces code" $ do
            let stmt = SLoopFor "i" (EInt 10) (EInt 0) [SExpr (EInt 0)]
            let instrs = compileStmtVM stmt
            instrs `shouldSatisfy` (\xs -> not (null xs))

        it "while loop with constant false condition" $ do
            let stmt = SLoopWhile (EInt 0) [SExpr (EInt 0)]
            let instrs = compileStmtVM stmt
            instrs `shouldSatisfy` (\xs -> not (null xs))

    describe "Compiler - Multiple Statement Blocks" $ do
        it "multiple sequential statements compile in order" $ do
            let func =
                    Function
                        "test"
                        []
                        TInt
                        [ SExpr (EInt 1)
                        , SExpr (EInt 2)
                        , SPush (EInt 3)
                        ]
            case compileFunction emptyEnv func of
                Right (insts, _) -> any isIRet insts `shouldBe` True
                Left err         -> expectationFailure $ show err

        it "statements with mixed control flow" $ do
            let func =
                    Function
                        "test"
                        []
                        TInt
                        [ SIf (EInt 1) [SExpr (EInt 0)] [] Nothing
                        , SLoopWhile (EInt 1) [SPush (EInt 0)]
                        ]
            case compileFunction emptyEnv func of
                Right (insts, _) -> any isIRet insts `shouldBe` True
                Left err         -> expectationFailure $ show err

isLeft :: Either a b -> Bool
isLeft (Left _) = True
isLeft _        = False

containsInstr :: (Instruction -> Bool) -> [Instruction] -> Bool
containsInstr predicate = any predicate

isJumpIfFalse :: Instruction -> Bool
isJumpIfFalse (IJumpIfFalse _) = True
isJumpIfFalse _                = False

isJumpInstr :: Instruction -> Bool
isJumpInstr (IJump _) = True
isJumpInstr _         = False

isSetVar :: String -> Instruction -> Bool
isSetVar name (ISetVar varName) = name == varName
isSetVar _ _                    = False

isRight :: Either a b -> Bool
isRight (Right _) = True
isRight _         = False

isJump :: Instruction -> Bool
isJump (IJump _) = True
isJump _         = False

isISetVar :: Instruction -> Bool
isISetVar (ISetVar _) = True
isISetVar _           = False

isIRet :: Instruction -> Bool
isIRet IRet = True
isIRet _    = False

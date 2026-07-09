{-
-- EPITECH PROJECT, 2025
-- bsglodas
-- File description:
-- ParserSpec - Test suite for Parser module
-- See TEST_DOCUMENTATION.md for detailed test purpose
-}

module ParserSpec (spec) where

import           AST
import           Parser
import           Test.Hspec

-- Helper to extract functions from parseWithImportsAndCallFilename
parseFunctions :: String -> Either ParseError [Function]
parseFunctions code = case parseWithImportsAndCallFilename "<test>" code of
    Right (_, funcs, _) -> Right funcs
    Left err            -> Left err

spec :: Spec
spec = do
    describe "Parser - Basic Types" $ do
        it "parses int type" $
            parseFunctions "fun test nothing -> int nofun"
                `shouldBe` Right [Function "test" [] TInt []]

        it "parses float type" $
            parseFunctions "fun test nothing -> float nofun"
                `shouldBe` Right [Function "test" [] TFloat []]

        it "parses bool type" $
            parseFunctions "fun test nothing -> bool nofun"
                `shouldBe` Right [Function "test" [] TBool []]

        it "parses char type" $
            parseFunctions "fun test nothing -> char nofun"
                `shouldBe` Right [Function "test" [] TChar []]

        it "parses string type" $
            parseFunctions "fun test nothing -> string nofun"
                `shouldBe` Right [Function "test" [] TString []]

        it "parses nothing type" $
            parseFunctions "fun test nothing -> nothing nofun"
                `shouldBe` Right [Function "test" [] TNothing []]

        it "parses list type" $
            parseFunctions "fun test nothing -> list int nofun"
                `shouldBe` Right [Function "test" [] (TList [TInt]) []]

    describe "Parser - Parameters" $ do
        it "parses function with no parameters" $
            parseFunctions "fun test nothing -> int nofun"
                `shouldBe` Right [Function "test" [] TInt []]

        it "parses function with single parameter" $
            parseFunctions "fun test int a -> int nofun"
                `shouldBe` Right [Function "test" [Param TInt "a"] TInt []]

        it "parses function with multiple parameters" $
            parseFunctions "fun test int a, float b, bool c -> int nofun"
                `shouldBe` Right
                    [ Function
                        "test"
                        [Param TInt "a", Param TFloat "b", Param TBool "c"]
                        TInt
                        []
                    ]

    describe "Parser - Variable Assignment" $ do
        it "parses simple int assignment" $
            parseFunctions "fun test nothing -> nothing\n~ int x = 5\nnofun"
                `shouldBe` Right [Function "test" [] TNothing [SAssign TInt "x" (EInt 5)]]

        it "parses float assignment" $
            parseFunctions "fun test nothing -> nothing\n~ float y = 3\nnofun"
                `shouldBe` Right [Function "test" [] TNothing [SAssign TFloat "y" (EInt 3)]]

        it "parses bool assignment" $
            parseFunctions "fun test nothing -> nothing\n~ bool z = true\nnofun"
                `shouldBe` Right [Function "test" [] TNothing [SAssign TBool "z" (EBool True)]]

        it "parses assignment with negative value" $
            parseFunctions "fun test nothing -> nothing\n~ int x = -10\nnofun"
                `shouldBe` Right [Function "test" [] TNothing [SAssign TInt "x" (EUnaryOp UNeg (EInt 10))]]

        it "parses char assignment with escape" $
            parseFunctions "fun test nothing -> nothing\n~ char c = '\\n'\nnofun"
                `shouldBe` Right [Function "test" [] TNothing [SAssign TChar "c" (EChar '\n')]]

        it "parses char assignment with null escape" $
            parseFunctions "fun test nothing -> nothing\n~ char c = '\\0'\nnofun"
                `shouldBe` Right [Function "test" [] TNothing [SAssign TChar "c" (EChar '\0')]]

        it "parses string assignment with escape" $
            parseFunctions "fun test nothing -> nothing\n~ string s = \"Line\\tTab\"\nnofun"
                `shouldBe` Right [Function "test" [] TNothing [SAssign TString "s" (EString "Line\tTab")]]

        it "parses string with interpolation" $
            parseFunctions "fun test nothing -> nothing\n~ show \"jai {a} ans\"\nnofun"
                `shouldBe` Right
                    [ Function
                        "test"
                        []
                        TNothing
                        [ SShow
                            ( EStringInterp
                                [ SPText "jai "
                                , SPExpr (EVar "a")
                                , SPText " ans"
                                ]
                            )
                        ]
                    ]

        it "parses list assignment" $
            parseFunctions "fun test nothing -> nothing\n~ list int values = [1, 2, 3]\nnofun"
                `shouldBe` Right
                    [ Function
                        "test"
                        []
                        TNothing
                        [ SAssign
                            (TList [TInt])
                            "values"
                            (EList [EInt 1, EInt 2, EInt 3])
                        ]
                    ]

        it "parses reassignment without type" $
            parseFunctions "fun test nothing -> nothing\n~ string s = \"hello\"\n~ s = \"world\"\nnofun"
                `shouldBe` Right
                    [ Function
                        "test"
                        []
                        TNothing
                        [ SAssign TString "s" (EString "hello")
                        , SAssign TNothing "s" (EString "world")
                        ]
                    ]

    describe "Parser - Compound Assignment Operators" $ do
        it "parses += operator" $
            parseFunctions "fun test nothing -> nothing\n~ x += 5\nnofun"
                `shouldBe` Right [Function "test" [] TNothing [SCompoundAssign OpPlusEq "x" (EInt 5)]]

        it "parses -= operator" $
            parseFunctions "fun test nothing -> nothing\n~ x -= 3\nnofun"
                `shouldBe` Right [Function "test" [] TNothing [SCompoundAssign OpMinusEq "x" (EInt 3)]]

        it "parses *= operator" $
            parseFunctions "fun test nothing -> nothing\n~ x *= 2\nnofun"
                `shouldBe` Right [Function "test" [] TNothing [SCompoundAssign OpMulEq "x" (EInt 2)]]

        it "parses /= operator" $
            parseFunctions "fun test nothing -> nothing\n~ x /= 2\nnofun"
                `shouldBe` Right [Function "test" [] TNothing [SCompoundAssign OpDivEq "x" (EInt 2)]]

        it "parses %= operator" $
            parseFunctions "fun test nothing -> nothing\n~ x %= 2\nnofun"
                `shouldBe` Right [Function "test" [] TNothing [SCompoundAssign OpModEq "x" (EInt 2)]]

    describe "Parser - Binary Operators" $ do
        it "parses addition" $
            parseFunctions "fun test nothing -> nothing\n~ 5 + 3\nnofun"
                `shouldBe` Right [Function "test" [] TNothing [SExpr (EBinOp OAdd (EInt 5) (EInt 3))]]

        it "parses subtraction" $
            parseFunctions "fun test nothing -> nothing\n~ 10 - 4\nnofun"
                `shouldBe` Right [Function "test" [] TNothing [SExpr (EBinOp OSub (EInt 10) (EInt 4))]]

        it "parses multiplication" $
            parseFunctions "fun test nothing -> nothing\n~ 3 * 7\nnofun"
                `shouldBe` Right [Function "test" [] TNothing [SExpr (EBinOp OMul (EInt 3) (EInt 7))]]

        it "parses division" $
            parseFunctions "fun test nothing -> nothing\n~ 20 / 4\nnofun"
                `shouldBe` Right [Function "test" [] TNothing [SExpr (EBinOp ODiv (EInt 20) (EInt 4))]]

        it "parses modulo" $
            parseFunctions "fun test nothing -> nothing\n~ 10 % 3\nnofun"
                `shouldBe` Right [Function "test" [] TNothing [SExpr (EBinOp OMod (EInt 10) (EInt 3))]]

    describe "Parser - Comparison Operators" $ do
        it "parses less than" $
            parseFunctions "fun test nothing -> nothing\n~ 5 < 10\nnofun"
                `shouldBe` Right [Function "test" [] TNothing [SExpr (EBinOp OLess (EInt 5) (EInt 10))]]

        it "parses greater than" $
            parseFunctions "fun test nothing -> nothing\n~ 10 > 5\nnofun"
                `shouldBe` Right [Function "test" [] TNothing [SExpr (EBinOp OGreater (EInt 10) (EInt 5))]]

        it "parses less than or equal" $
            parseFunctions "fun test nothing -> nothing\n~ 5 <= 5\nnofun"
                `shouldBe` Right [Function "test" [] TNothing [SExpr (EBinOp OLessEq (EInt 5) (EInt 5))]]

        it "parses greater than or equal" $
            parseFunctions "fun test nothing -> nothing\n~ 10 >= 5\nnofun"
                `shouldBe` Right [Function "test" [] TNothing [SExpr (EBinOp OGreaterEq (EInt 10) (EInt 5))]]

        it "parses equal" $
            parseFunctions "fun test nothing -> nothing\n~ 5 == 5\nnofun"
                `shouldBe` Right [Function "test" [] TNothing [SExpr (EBinOp OEq (EInt 5) (EInt 5))]]

        it "parses not equal" $
            parseFunctions "fun test nothing -> nothing\n~ 5 != 3\nnofun"
                `shouldBe` Right [Function "test" [] TNothing [SExpr (EBinOp ONotEq (EInt 5) (EInt 3))]]

    describe "Parser - Logical Operators" $ do
        it "parses logical AND" $
            parseFunctions "fun test nothing -> nothing\n~ 1 && 2\nnofun"
                `shouldBe` Right [Function "test" [] TNothing [SExpr (EBinOp OAnd (EInt 1) (EInt 2))]]

        it "parses logical OR" $
            parseFunctions "fun test nothing -> nothing\n~ 1 || 0\nnofun"
                `shouldBe` Right [Function "test" [] TNothing [SExpr (EBinOp OOr (EInt 1) (EInt 0))]]

    describe "Parser - Unary Operators" $ do
        it "parses unary negation" $
            parseFunctions "fun test nothing -> nothing\n~ -42\nnofun"
                `shouldBe` Right [Function "test" [] TNothing [SExpr (EUnaryOp UNeg (EInt 42))]]

        it "parses logical NOT" $
            parseFunctions "fun test nothing -> nothing\n~ !1\nnofun"
                `shouldBe` Right [Function "test" [] TNothing [SExpr (EUnaryOp UNot (EInt 1))]]

    describe "Parser - Postfix Operators" $ do
        it "parses post-increment" $
            parseFunctions "fun test nothing -> nothing\n~ a++\nnofun"
                `shouldBe` Right [Function "test" [] TNothing [SExpr (EUnaryOp (UPostInc 1) (EVar "a"))]]

        it "parses multi post-increment" $
            parseFunctions "fun test nothing -> nothing\n~ a++++\nnofun"
                `shouldBe` Right [Function "test" [] TNothing [SExpr (EUnaryOp (UPostInc 3) (EVar "a"))]]

        it "parses post-decrement" $
            parseFunctions "fun test nothing -> nothing\n~ a--\nnofun"
                `shouldBe` Right [Function "test" [] TNothing [SExpr (EUnaryOp (UPostDec 1) (EVar "a"))]]

        it "parses multi post-decrement" $
            parseFunctions "fun test nothing -> nothing\n~ a---\nnofun"
                `shouldBe` Right [Function "test" [] TNothing [SExpr (EUnaryOp (UPostDec 2) (EVar "a"))]]

    describe "Parser - Index Expressions" $ do
        it "parses simple bracket access" $
            parseFunctions "fun test nothing -> nothing\n~ show text[0]\nnofun"
                `shouldBe` Right [Function "test" [] TNothing [SShow (EIndex (EVar "text") (EInt 0))]]

        it "parses chained bracket access" $
            parseFunctions "fun test nothing -> nothing\n~ show matrix[1][2]\nnofun"
                `shouldBe` Right
                    [ Function
                        "test"
                        []
                        TNothing
                        [ SShow
                            ( EIndex
                                (EIndex (EVar "matrix") (EInt 1))
                                (EInt 2)
                            )
                        ]
                    ]

    describe "Parser - Show Statement" $ do
        it "parses show with integer" $
            parseFunctions "fun test nothing -> nothing\n~ show 42\nnofun"
                `shouldBe` Right [Function "test" [] TNothing [SShow (EInt 42)]]

        it "parses show with variable" $
            parseFunctions "fun test nothing -> nothing\n~ show x\nnofun"
                `shouldBe` Right [Function "test" [] TNothing [SShow (EVar "x")]]

        it "parses show with expression" $
            parseFunctions "fun test nothing -> nothing\n~ show 5 + 3\nnofun"
                `shouldBe` Right [Function "test" [] TNothing [SShow (EBinOp OAdd (EInt 5) (EInt 3))]]

    describe "Parser - Push Statement" $ do
        it "parses push with integer" $
            parseFunctions "fun test nothing -> nothing\n~ push 42\nnofun"
                `shouldBe` Right [Function "test" [] TNothing [SPush (EInt 42)]]

        it "parses push with variable" $
            parseFunctions "fun test nothing -> nothing\n~ push x\nnofun"
                `shouldBe` Right [Function "test" [] TNothing [SPush (EVar "x")]]

    describe "Parser - Stop and Skip Statements" $ do
        it "parses stop statement" $
            parseFunctions "fun test nothing -> nothing\n~ stop\nnofun"
                `shouldBe` Right [Function "test" [] TNothing [SStop]]

        it "parses skip statement" $
            parseFunctions "fun test nothing -> nothing\n~ skip\nnofun"
                `shouldBe` Right [Function "test" [] TNothing [SSkip]]

    describe "Parser - Loops" $ do
        it "parses loop-for statement" $
            parseFunctions "fun test nothing -> nothing\n~ loop i from 0 to 2\n    ~ show i\n~ noloop\nnofun"
                `shouldBe` Right
                    [ Function
                        "test"
                        []
                        TNothing
                        [SLoopFor "i" (EInt 0) (EInt 2) [SShow (EVar "i")]]
                    ]

        it "parses loop-each statement" $
            parseFunctions "fun test nothing -> nothing\n~ loop each ch in msg\n~ show ch\n~ noloop\nnofun"
                `shouldBe` Right
                    [ Function
                        "test"
                        []
                        TNothing
                        [SLoopForEach "ch" (EVar "msg") [SShow (EVar "ch")]]
                    ]

        it "parses loop-if statement" $
            parseFunctions "fun test nothing -> nothing\n~ loop if a < 2\n    ~ show a\n~ noloop\nnofun"
                `shouldBe` Right
                    [ Function
                        "test"
                        []
                        TNothing
                        [ SLoopWhile
                            (EBinOp OLess (EVar "a") (EInt 2))
                            [SShow (EVar "a")]
                        ]
                    ]

    describe "Parser - If Statement" $ do
        it "parses simple if" $
            parseFunctions "fun test nothing -> nothing\n~ if a < 2\n    ~ show a\n~ noif\nnofun"
                `shouldBe` Right
                    [ Function
                        "test"
                        []
                        TNothing
                        [ SIf
                            (EBinOp OLess (EVar "a") (EInt 2))
                            [SShow (EVar "a")]
                            []
                            Nothing
                        ]
                    ]

        it "parses if with else if and else" $
            parseFunctions "fun test nothing -> nothing\n~ if a < 2\n    ~ show a\n~ else if a == 2\n    ~ show a\n~ else\n    ~ show 3\n~ noif\nnofun"
                `shouldBe` Right
                    [ Function
                        "test"
                        []
                        TNothing
                        [ SIf
                            (EBinOp OLess (EVar "a") (EInt 2))
                            [SShow (EVar "a")]
                            [(EBinOp OEq (EVar "a") (EInt 2), [SShow (EVar "a")])]
                            (Just [SShow (EInt 3)])
                        ]
                    ]

        it "parses if with elif" $
            parseFunctions "fun test nothing -> nothing\n~ if a < 2\n    ~ show a\n~ elif a == 2\n    ~ show a\n~ else\n    ~ show 3\n~ noif\nnofun"
                `shouldBe` Right
                    [ Function
                        "test"
                        []
                        TNothing
                        [ SIf
                            (EBinOp OLess (EVar "a") (EInt 2))
                            [SShow (EVar "a")]
                            [(EBinOp OEq (EVar "a") (EInt 2), [SShow (EVar "a")])]
                            (Just [SShow (EInt 3)])
                        ]
                    ]

    describe "Parser - Multiple Statements" $ do
        it "parses multiple assignments" $
            parseFunctions "fun test nothing -> nothing\n~ int x = 5\n~ int y = 10\nnofun"
                `shouldBe` Right
                    [ Function
                        "test"
                        []
                        TNothing
                        [SAssign TInt "x" (EInt 5), SAssign TInt "y" (EInt 10)]
                    ]

        it "parses mixed statements" $
            parseFunctions "fun test nothing -> nothing\n~ int x = 5\n~ x += 3\n~ show x\nnofun"
                `shouldBe` Right
                    [ Function
                        "test"
                        []
                        TNothing
                        [ SAssign TInt "x" (EInt 5)
                        , SCompoundAssign OpPlusEq "x" (EInt 3)
                        , SShow (EVar "x")
                        ]
                    ]

    describe "Parser - Comments" $ do
        it "ignores single-line comments" $
            parseFunctions "fun test nothing -> int >.<comment\n~ 42\nnofun"
                `shouldBe` Right [Function "test" [] TInt [SExpr (EInt 42)]]

        it "ignores multi-line comments" $
            parseFunctions "fun test nothing -> int <.< big\ncomment >.> ~ 42\nnofun"
                `shouldBe` Right [Function "test" [] TInt [SExpr (EInt 42)]]

    describe "Parser - Operator Precedence" $ do
        it "parses addition before multiplication correctly" $
            parseFunctions "fun test nothing -> nothing\n~ 2 + 3 * 4\nnofun"
                `shouldBe` Right
                    [ Function
                        "test"
                        []
                        TNothing
                        [SExpr (EBinOp OAdd (EInt 2) (EBinOp OMul (EInt 3) (EInt 4)))]
                    ]

        it "parses comparison before logical AND" $
            parseFunctions "fun test nothing -> nothing\n~ 5 < 10 && 3 > 1\nnofun"
                `shouldBe` Right
                    [ Function
                        "test"
                        []
                        TNothing
                        [SExpr (EBinOp OAnd (EBinOp OLess (EInt 5) (EInt 10)) (EBinOp OGreater (EInt 3) (EInt 1)))]
                    ]

    describe "Parser - Parentheses" $ do
        it "parses parenthesized expression" $
            parseFunctions "fun test nothing -> nothing\n~ (5 + 3) * 2\nnofun"
                `shouldBe` Right
                    [ Function
                        "test"
                        []
                        TNothing
                        [SExpr (EBinOp OMul (EBinOp OAdd (EInt 5) (EInt 3)) (EInt 2))]
                    ]

    describe "Parser - Function Calls" $ do
        it "parses function call with no arguments" $
            parseFunctions "fun test nothing -> nothing\n~ foo()\nnofun"
                `shouldBe` Right [Function "test" [] TNothing [SExpr (ECall "foo" [])]]

        it "parses function call with one argument" $
            parseFunctions "fun test nothing -> nothing\n~ bar(42)\nnofun"
                `shouldBe` Right [Function "test" [] TNothing [SExpr (ECall "bar" [EInt 42])]]

        it "parses function call with multiple arguments" $
            parseFunctions "fun test nothing -> nothing\n~ baz(1, 2, 3)\nnofun"
                `shouldBe` Right
                    [ Function
                        "test"
                        []
                        TNothing
                        [SExpr (ECall "baz" [EInt 1, EInt 2, EInt 3])]
                    ]

    describe "Parser - For Loop" $ do
        it "parses simple for loop" $
            parseFunctions "fun test nothing -> nothing\n~ loop i from 0 to 10\n~ show i\n~ noloop\nnofun"
                `shouldBe` Right
                    [ Function
                        "test"
                        []
                        TNothing
                        [SLoopFor "i" (EInt 0) (EInt 10) [SShow (EVar "i")]]
                    ]

        it "parses for loop with multiple statements" $
            parseFunctions "fun test nothing -> nothing\n~ loop x from 0 to 5\n~ int y = 10\n~ show y\n~ noloop\nnofun"
                `shouldBe` Right
                    [ Function
                        "test"
                        []
                        TNothing
                        [ SLoopFor
                            "x"
                            (EInt 0)
                            (EInt 5)
                            [ SAssign TInt "y" (EInt 10)
                            , SShow (EVar "y")
                            ]
                        ]
                    ]

    describe "Parser - While Loop" $ do
        it "parses simple while loop" $
            parseFunctions "fun test nothing -> nothing\n~ loop if 1 < 10\n~ show 5\n~ noloop\nnofun"
                `shouldBe` Right
                    [ Function
                        "test"
                        []
                        TNothing
                        [SLoopWhile (EBinOp OLess (EInt 1) (EInt 10)) [SShow (EInt 5)]]
                    ]

        it "parses while loop with variable condition" $
            parseFunctions "fun test nothing -> nothing\n~ loop if x > 0\n~ x -= 1\n~ noloop\nnofun"
                `shouldBe` Right
                    [ Function
                        "test"
                        []
                        TNothing
                        [ SLoopWhile
                            (EBinOp OGreater (EVar "x") (EInt 0))
                            [SCompoundAssign OpMinusEq "x" (EInt 1)]
                        ]
                    ]

        it "parses while loop with multiple statements" $
            parseFunctions "fun test nothing -> nothing\n~ loop if true\n~ show 1\n~ show 2\n~ noloop\nnofun"
                `shouldBe` Right
                    [ Function
                        "test"
                        []
                        TNothing
                        [SLoopWhile (EBool True) [SShow (EInt 1), SShow (EInt 2)]]
                    ]

    describe "Parser - If Statement" $ do
        it "parses simple if" $
            parseFunctions "fun test nothing -> nothing\n~ if 1 < 2\n~ show 1\n~ noif\nnofun"
                `shouldBe` Right
                    [ Function
                        "test"
                        []
                        TNothing
                        [SIf (EBinOp OLess (EInt 1) (EInt 2)) [SShow (EInt 1)] [] Nothing]
                    ]

        it "parses if with multiple statements" $
            parseFunctions "fun test nothing -> nothing\n~ if x > 5\n~ show 1\n~ show 2\n~ noif\nnofun"
                `shouldBe` Right
                    [ Function
                        "test"
                        []
                        TNothing
                        [SIf (EBinOp OGreater (EVar "x") (EInt 5)) [SShow (EInt 1), SShow (EInt 2)] [] Nothing]
                    ]

        it "parses if-else" $
            parseFunctions "fun test nothing -> nothing\n~ if 1 < 2\n~ show 1\n~ else\n~ show 2\n~ noif\nnofun"
                `shouldBe` Right
                    [ Function
                        "test"
                        []
                        TNothing
                        [SIf (EBinOp OLess (EInt 1) (EInt 2)) [SShow (EInt 1)] [] (Just [SShow (EInt 2)])]
                    ]

        it "parses if-else-if" $
            parseFunctions "fun test nothing -> nothing\n~ if 1 < 2\n~ show 1\n~ else if 2 < 3\n~ show 2\n~ noif\nnofun"
                `shouldBe` Right
                    [ Function
                        "test"
                        []
                        TNothing
                        [ SIf
                            (EBinOp OLess (EInt 1) (EInt 2))
                            [SShow (EInt 1)]
                            [(EBinOp OLess (EInt 2) (EInt 3), [SShow (EInt 2)])]
                            Nothing
                        ]
                    ]

        it "parses if-else-if-else" $
            parseFunctions "fun test nothing -> nothing\n~ if 1 > 2\n~ show 1\n~ else if 2 > 3\n~ show 2\n~ else\n~ show 3\n~ noif\nnofun"
                `shouldBe` Right
                    [ Function
                        "test"
                        []
                        TNothing
                        [ SIf
                            (EBinOp OGreater (EInt 1) (EInt 2))
                            [SShow (EInt 1)]
                            [(EBinOp OGreater (EInt 2) (EInt 3), [SShow (EInt 2)])]
                            (Just [SShow (EInt 3)])
                        ]
                    ]

        it "parses multiple else-if chains" $
            parseFunctions "fun test nothing -> nothing\n~ if 1 > 2\n~ show 1\n~ else if 2 > 3\n~ show 2\n~ else if 3 > 4\n~ show 3\n~ noif\nnofun"
                `shouldBe` Right
                    [ Function
                        "test"
                        []
                        TNothing
                        [ SIf
                            (EBinOp OGreater (EInt 1) (EInt 2))
                            [SShow (EInt 1)]
                            [ (EBinOp OGreater (EInt 2) (EInt 3), [SShow (EInt 2)])
                            , (EBinOp OGreater (EInt 3) (EInt 4), [SShow (EInt 3)])
                            ]
                            Nothing
                        ]
                    ]

    describe "Parser - Memory Operations" $ do
        it "parses pointer type" $
            parseFunctions "fun test nothing -> pointew nofun"
                `shouldBe` Right [Function "test" [] TPointer []]

        it "parses malloc expression" $
            parseFunctions "fun test nothing -> pointew\n~ mawwoc(100)\nnofun"
                `shouldBe` Right
                    [ Function "test" [] TPointer [SExpr (EMalloc (EInt 100))]
                    ]

        it "parses free statement" $
            parseFunctions "fun test pointew ptw -> nothing\n~ fwee(ptw)\nnofun"
                `shouldBe` Right
                    [ Function
                        "test"
                        [Param TPointer "ptw"]
                        TNothing
                        [SFree (EVar "ptw")]
                    ]

        it "parses memread expression" $
            parseFunctions "fun test pointew ptw -> int\n~ memwead(ptw, 0)\nnofun"
                `shouldBe` Right
                    [ Function
                        "test"
                        [Param TPointer "ptw"]
                        TInt
                        [SExpr (EMemRead (EVar "ptw") (EInt 0))]
                    ]

        it "parses memwrite statement" $
            parseFunctions "fun test pointew ptw -> nothing\n~ memwwite(ptw, 0, 42)\nnofun"
                `shouldBe` Right
                    [ Function
                        "test"
                        [Param TPointer "ptw"]
                        TNothing
                        [SMemWrite (EVar "ptw") (EInt 0) (EInt 42)]
                    ]

        it "parses memsize expression" $
            parseFunctions "fun test pointew ptw -> int\n~ memsizew(ptw)\nnofun"
                `shouldBe` Right
                    [ Function
                        "test"
                        [Param TPointer "ptw"]
                        TInt
                        [SExpr (EMemSize (EVar "ptw"))]
                    ]

        it "parses malloc with variable assignment" $
            parseFunctions "fun test nothing -> nothing\n~ pointew p = mawwoc(50)\nnofun"
                `shouldBe` Right
                    [ Function
                        "test"
                        []
                        TNothing
                        [SAssign TPointer "p" (EMalloc (EInt 50))]
                    ]

    describe "Parser - Multiple Functions" $ do
        it "parses multiple functions" $
            parseFunctions "fun foo nothing -> int\n~ 42\nnofun\nfun bar nothing -> int\n~ 10\nnofun"
                `shouldBe` Right
                    [ Function "foo" [] TInt [SExpr (EInt 42)]
                    , Function "bar" [] TInt [SExpr (EInt 10)]
                    ]

    describe "Parser - Imports" $ do
        it "parses import all" $ do
            case parseWithImportsAndCallFilename "test.uwu" "bring * from file.uwu" of
                Right (imports, _, _) -> imports `shouldBe` [ImportAll "file.uwu"]
                Left err -> expectationFailure $ "Expected success, got: " ++ show err

        it "parses import specific functions" $ do
            case parseWithImportsAndCallFilename "test.uwu" "bring foo, bar from file.uwu" of
                Right (imports, _, _) -> imports `shouldBe` [ImportSpecific ["foo", "bar"] "file.uwu"]
                Left err -> expectationFailure $ "Expected success, got: " ++ show err

        it "parses import with path containing dots" $ do
            case parseWithImportsAndCallFilename "test.uwu" "bring * from ./lib/utils.uwu" of
                Right (imports, _, _) -> imports `shouldBe` [ImportAll "./lib/utils.uwu"]
                Left err -> expectationFailure $ "Expected success, got: " ++ show err

        it "parses multiple imports" $ do
            case parseWithImportsAndCallFilename "test.uwu" "bring foo from a.uwu\nbring bar from b.uwu" of
                Right (imports, _, _) -> imports `shouldBe` [ImportSpecific ["foo"] "a.uwu", ImportSpecific ["bar"] "b.uwu"]
                Left err -> expectationFailure $ "Expected success, got: " ++ show err

    describe "Parser - Edge Cases" $ do
        it "parses float with decimal point" $ do
            parseFunctions "fun test nothing -> nothing\n~ float x = 3.14\nnofun"
                `shouldBe` Right [Function "test" [] TNothing [SAssign TFloat "x" (EFloat 3.14)]]

        it "parses negative float" $ do
            parseFunctions "fun test nothing -> nothing\n~ float x = -3.14\nnofun"
                `shouldBe` Right [Function "test" [] TNothing [SAssign TFloat "x" (EUnaryOp UNeg (EFloat 3.14))]]

        it "parses nested parentheses" $ do
            parseFunctions "fun test nothing -> nothing\n~ ((5 + 3) * 2)\nnofun"
                `shouldBe` Right [Function "test" [] TNothing [SExpr (EBinOp OMul (EBinOp OAdd (EInt 5) (EInt 3)) (EInt 2))]]

        it "parses complex expression with all operators" $ do
            parseFunctions "fun test nothing -> nothing\n~ 1 + 2 * 3 - 4 / 2\nnofun"
                `shouldBe` Right
                    [ Function
                        "test"
                        []
                        TNothing
                        [ SExpr
                            ( EBinOp
                                OSub
                                (EBinOp OAdd (EInt 1) (EBinOp OMul (EInt 2) (EInt 3)))
                                (EBinOp ODiv (EInt 4) (EInt 2))
                            )
                        ]
                    ]

        it "parses string with escape sequences" $ do
            parseFunctions "fun test nothing -> nothing\n~ string s = \"hello\\nworld\"\nnofun"
                `shouldBe` Right [Function "test" [] TNothing [SAssign TString "s" (EString "hello\nworld")]]

        it "parses char with escape sequences" $ do
            parseFunctions "fun test nothing -> nothing\n~ char c = '\\t'\nnofun"
                `shouldBe` Right [Function "test" [] TNothing [SAssign TChar "c" (EChar '\t')]]

        it "parses empty list" $ do
            parseFunctions "fun test nothing -> nothing\n~ list int lst = []\nnofun"
                `shouldBe` Right [Function "test" [] TNothing [SAssign (TList [TInt]) "lst" (EList [])]]

        it "parses list with single element" $ do
            parseFunctions "fun test nothing -> nothing\n~ list int lst = [42]\nnofun"
                `shouldBe` Right [Function "test" [] TNothing [SAssign (TList [TInt]) "lst" (EList [EInt 42])]]

        it "parses nested list type" $ do
            parseFunctions "fun test nothing -> list list int nofun"
                `shouldBe` Right [Function "test" [] (TList [TList [TInt]]) []]

    describe "Parser - Error Cases" $ do
        it "fails on incomplete function" $ do
            case parseWithImportsAndCallFilename "test.uwu" "fun test nothing -> int" of
                Left _ -> return () -- Expected error
                Right _ -> expectationFailure "Expected parse error for incomplete function"

        it "fails on missing return type" $ do
            case parseWithImportsAndCallFilename "test.uwu" "fun test nothing ->" of
                Left _ -> return () -- Expected error
                Right _ -> expectationFailure "Expected parse error for missing return type"

        it "fails on invalid operator" $ do
            case parseWithImportsAndCallFilename "test.uwu" "fun test nothing -> nothing\n~ 5 @ 3\nnofun" of
                Left _ -> return () -- Expected error
                Right _ -> expectationFailure "Expected parse error for invalid operator"

        it "fails on unclosed string" $ do
            case parseWithImportsAndCallFilename "test.uwu" "fun test nothing -> nothing\n~ string s = \"hello\nnofun" of
                Left _ -> return () -- Expected error
                Right _ -> expectationFailure "Expected parse error for unclosed string"

        it "fails on unclosed comment" $ do
            case parseWithImportsAndCallFilename "test.uwu" "fun test nothing -> int <.< comment nofun" of
                Left _ -> return () -- Expected error
                Right _ -> expectationFailure "Expected parse error for unclosed comment"

    describe "Parser - Complex Statements" $ do
        it "parses nested if statements" $ do
            parseFunctions "fun test nothing -> nothing\n~ if 1 < 2\n~ if 3 < 4\n~ show 1\n~ noif\n~ noif\nnofun"
                `shouldBe` Right
                    [ Function
                        "test"
                        []
                        TNothing
                        [ SIf
                            (EBinOp OLess (EInt 1) (EInt 2))
                            [ SIf
                                (EBinOp OLess (EInt 3) (EInt 4))
                                [SShow (EInt 1)]
                                []
                                Nothing
                            ]
                            []
                            Nothing
                        ]
                    ]

        it "parses nested loops" $ do
            parseFunctions "fun test nothing -> nothing\n~ loop i from 0 to 2\n~ loop j from 0 to 1\n~ show i\n~ noloop\n~ noloop\nnofun"
                `shouldBe` Right
                    [ Function
                        "test"
                        []
                        TNothing
                        [ SLoopFor
                            "i"
                            (EInt 0)
                            (EInt 2)
                            [SLoopFor "j" (EInt 0) (EInt 1) [SShow (EVar "i")]]
                        ]
                    ]

        it "parses function call with no arguments" $ do
            parseFunctions "fun test nothing -> nothing\n~ foo()\nnofun"
                `shouldBe` Right [Function "test" [] TNothing [SExpr (ECall "foo" [])]]

        it "parses function call with expression arguments" $ do
            parseFunctions "fun test nothing -> nothing\n~ foo(1 + 2, 3 * 4)\nnofun"
                `shouldBe` Right
                    [ Function
                        "test"
                        []
                        TNothing
                        [ SExpr
                            ( ECall
                                "foo"
                                [ EBinOp OAdd (EInt 1) (EInt 2)
                                , EBinOp OMul (EInt 3) (EInt 4)
                                ]
                            )
                        ]
                    ]

    describe "Parser - Memory Operations" $ do
        it "parses memread with expressions" $ do
            parseFunctions "fun test pointew p -> int\n~ memwead(p, 0 + 1)\nnofun"
                `shouldBe` Right
                    [ Function
                        "test"
                        [Param TPointer "p"]
                        TInt
                        [SExpr (EMemRead (EVar "p") (EBinOp OAdd (EInt 0) (EInt 1)))]
                    ]

        it "parses memwrite with expressions" $ do
            parseFunctions "fun test pointew p -> nothing\n~ memwwite(p, 0, 42 + 1)\nnofun"
                `shouldBe` Right
                    [ Function
                        "test"
                        [Param TPointer "p"]
                        TNothing
                        [SMemWrite (EVar "p") (EInt 0) (EBinOp OAdd (EInt 42) (EInt 1))]
                    ]

        it "parses memsize with expression" $ do
            parseFunctions "fun test pointew p -> int\n~ memsizew(p)\nnofun"
                `shouldBe` Right
                    [ Function
                        "test"
                        [Param TPointer "p"]
                        TInt
                        [SExpr (EMemSize (EVar "p"))]
                    ]

    describe "Parser - Whitespace Handling" $ do
        it "parses with extra whitespace" $ do
            parseFunctions "fun test   nothing   ->   int   nofun"
                `shouldBe` Right [Function "test" [] TInt []]

        it "parses with newlines" $ do
            parseFunctions "fun test\nnothing\n->\nint\nnofun"
                `shouldBe` Right [Function "test" [] TInt []]

        it "parses with mixed whitespace" $ do
            parseFunctions "fun   test   \n   nothing   \n   ->   \n   int   \n   nofun"
                `shouldBe` Right [Function "test" [] TInt []]

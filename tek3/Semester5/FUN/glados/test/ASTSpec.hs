{-
-- EPITECH PROJECT, 2025
-- bsglodas
-- File description:
-- ASTSpec - Test suite for AST module
-- See TEST_DOCUMENTATION.md for detailed test purpose
-}

module ASTSpec (spec) where

import           AST
import           Control.Monad (forM_)
import           Test.Hspec

shouldShow :: (Show a) => a -> String -> Expectation
shouldShow value expected = show value `shouldBe` expected

spec :: Spec
spec = do
    describe "Type" typeSpec
    describe "Expr" exprSpec
    describe "StringPart" stringPartSpec
    describe "Stmt" stmtSpec
    describe "Function" functionSpec
    describe "UnaryOp" unaryOpSpec
    describe "CompoundOp" compoundOpSpec
    describe "Import" importSpec
    describe "Param" paramSpec

-- | Test Type data type
typeSpec :: Spec
typeSpec = do
    it "creates TInt type" $ do
        let t = TInt
        t `shouldBe` TInt

    it "creates TFloat type" $ do
        let t = TFloat
        t `shouldBe` TFloat

    it "creates TBool type" $ do
        let t = TBool
        t `shouldBe` TBool

    it "creates TChar type" $ do
        let t = TChar
        t `shouldBe` TChar

    it "creates TString type" $ do
        let t = TString
        t `shouldBe` TString

    it "creates TNothing type" $ do
        let t = TNothing
        t `shouldBe` TNothing

    it "creates TList type with element types" $ do
        let t = TList [TInt, TString]
        t `shouldBe` TList [TInt, TString]

    it "creates empty TList type" $ do
        let t = TList []
        t `shouldBe` TList []

    -- Eq tests
    it "TInt equals itself" $ do
        TInt `shouldBe` TInt

    it "TInt not equals TFloat" $ do
        TInt /= TFloat `shouldBe` True

    it "TFloat not equals TBool" $ do
        TFloat /= TBool `shouldBe` True

    it "TList equals same types" $ do
        TList [TInt, TBool] `shouldBe` TList [TInt, TBool]

    it "TList not equals different types" $ do
        TList [TInt] /= TList [TFloat] `shouldBe` True

    describe "Show instances" $ do
        let cases =
                [ ("TInt", TInt, "TInt")
                , ("TFloat", TFloat, "TFloat")
                , ("TBool", TBool, "TBool")
                , ("TChar", TChar, "TChar")
                , ("TString", TString, "TString")
                , ("TList", TList [TInt, TBool], "TList [TInt,TBool]")
                , ("TPointer", TPointer, "TPointer")
                , ("TNothing", TNothing, "TNothing")
                ]
            (sampleValue, sampleExpected) =
                case cases of
                    [] -> error "Type show cases should not be empty"
                    (_, value, expected) : _ -> (value, expected)
        forM_ cases $ \(label, value, expected) ->
            it ("shows " ++ label) $ shouldShow value expected
        it "showsPrec for Type uses sample value" $ do
            showsPrec 0 sampleValue "" `shouldBe` sampleExpected
        it "showList for Type uses sample value" $ do
            showList [sampleValue] "" `shouldBe` show [sampleValue]

-- | Test Expr data type
exprSpec :: Spec
exprSpec = do
    it "creates EInt expression" $ do
        let e = EInt 42
        e `shouldBe` EInt 42

    it "creates EFloat expression" $ do
        let e = EFloat 3.14
        e `shouldBe` EFloat 3.14

    it "creates EBool expression (True)" $ do
        let e = EBool True
        e `shouldBe` EBool True

    it "creates EBool expression (False)" $ do
        let e = EBool False
        e `shouldBe` EBool False

    it "creates EVar expression" $ do
        let e = EVar "x"
        e `shouldBe` EVar "x"

    it "creates EChar expression" $ do
        let e = EChar 'a'
        e `shouldBe` EChar 'a'

    it "creates EString expression" $ do
        let e = EString "hello"
        e `shouldBe` EString "hello"

    it "creates EStringInterp expression" $ do
        let e = EStringInterp [SPText "hello ", SPExpr (EVar "name")]
        e `shouldBe` EStringInterp [SPText "hello ", SPExpr (EVar "name")]

    it "creates EBinOp expression for addition" $ do
        let e = EBinOp OAdd (EInt 5) (EInt 3)
        e `shouldBe` EBinOp OAdd (EInt 5) (EInt 3)

    it "creates EBinOp expression for subtraction" $ do
        let e = EBinOp OSub (EInt 10) (EInt 2)
        e `shouldBe` EBinOp OSub (EInt 10) (EInt 2)

    it "creates EBinOp expression for multiplication" $ do
        let e = EBinOp OMul (EInt 4) (EInt 5)
        e `shouldBe` EBinOp OMul (EInt 4) (EInt 5)

    it "creates EBinOp expression for division" $ do
        let e = EBinOp ODiv (EInt 20) (EInt 4)
        e `shouldBe` EBinOp ODiv (EInt 20) (EInt 4)

    it "creates EBinOp expression for comparison" $ do
        let e = EBinOp OLess (EInt 5) (EInt 10)
        e `shouldBe` EBinOp OLess (EInt 5) (EInt 10)

    it "creates EUnaryOp expression (negation)" $ do
        let e = EUnaryOp UNeg (EInt 5)
        e `shouldBe` EUnaryOp UNeg (EInt 5)

    it "creates EUnaryOp expression (logical not)" $ do
        let e = EUnaryOp UNot (EBool True)
        e `shouldBe` EUnaryOp UNot (EBool True)

    it "creates EUnaryOp expression (post-increment)" $ do
        let e = EUnaryOp (UPostInc 1) (EVar "x")
        e `shouldBe` EUnaryOp (UPostInc 1) (EVar "x")

    it "creates EUnaryOp expression (post-decrement)" $ do
        let e = EUnaryOp (UPostDec 1) (EVar "y")
        e `shouldBe` EUnaryOp (UPostDec 1) (EVar "y")

    it "creates ECall expression with arguments" $ do
        let e = ECall "add" [EInt 1, EInt 2]
        e `shouldBe` ECall "add" [EInt 1, EInt 2]

    it "creates ECall expression without arguments" $ do
        let e = ECall "getValue" []
        e `shouldBe` ECall "getValue" []

    it "creates EList expression with elements" $ do
        let e = EList [EInt 1, EInt 2, EInt 3]
        e `shouldBe` EList [EInt 1, EInt 2, EInt 3]

    it "creates empty EList expression" $ do
        let e = EList []
        e `shouldBe` EList []

    it "creates nested expressions" $ do
        let e = EBinOp OAdd (EBinOp OMul (EInt 2) (EInt 3)) (EInt 4)
        e `shouldBe` EBinOp OAdd (EBinOp OMul (EInt 2) (EInt 3)) (EInt 4)

    -- Eq and Show tests for Expr
    it "EInt equals same value" $ do
        EInt 42 `shouldBe` EInt 42

    it "EInt not equals different value" $ do
        EInt 42 /= EInt 43 `shouldBe` True

    it "EBool True equals itself" $ do
        EBool True `shouldBe` EBool True

    it "EBool True not equals EBool False" $ do
        EBool True /= EBool False `shouldBe` True

    it "EVar equals same variable" $ do
        EVar "x" `shouldBe` EVar "x"

    it "EVar not equals different variable" $ do
        EVar "x" /= EVar "y" `shouldBe` True

    it "EString equals same string" $ do
        EString "hello" `shouldBe` EString "hello"

    it "EBinOp equals same operation" $ do
        EBinOp OAdd (EInt 1) (EInt 2) `shouldBe` EBinOp OAdd (EInt 1) (EInt 2)

    it "EBinOp not equals different operator" $ do
        EBinOp OAdd (EInt 1) (EInt 2) /= EBinOp OSub (EInt 1) (EInt 2) `shouldBe` True

    describe "Show instances" $ do
        let cases =
                [ ("EInt", EInt 42, "EInt 42")
                , ("EFloat", EFloat 3.14, "EFloat 3.14")
                , ("EBool True", EBool True, "EBool True")
                , ("EVar", EVar "x", "EVar \"x\"")
                , ("EChar", EChar 'a', "EChar 'a'")
                , ("EString", EString "hello", "EString \"hello\"")
                ,
                    ( "EStringInterp"
                    , EStringInterp [SPText "hello", SPExpr (EVar "name")]
                    , "EStringInterp [SPText \"hello\",SPExpr EVar \"name\"]"
                    )
                , ("EBinOp", EBinOp OAdd (EInt 1) (EInt 2), "EBinOp OAdd EInt 1 EInt 2")
                ,
                    ( "EUnaryOp"
                    , EUnaryOp (UPostInc 1) (EVar "i")
                    , "EUnaryOp UPostInc 1 EVar \"i\""
                    )
                , ("ECall args", ECall "add" [EInt 1, EInt 2], "ECall \"add\" [EInt 1,EInt 2]")
                , ("ECall empty", ECall "getValue" [], "ECall \"getValue\" []")
                , ("EList", EList [EInt 1, EInt 2], "EList [EInt 1,EInt 2]")
                , ("EIndex", EIndex (EVar "arr") (EInt 0), "EIndex EVar \"arr\" EInt 0")
                , ("EMalloc", EMalloc (EInt 4), "EMalloc EInt 4")
                , ("EMemRead", EMemRead (EVar "ptr") (EInt 8), "EMemRead EVar \"ptr\" EInt 8")
                , ("EMemSize", EMemSize (EVar "arr"), "EMemSize EVar \"arr\"")
                ]
            (sampleValue, sampleExpected) =
                case cases of
                    [] -> error "Expr show cases should not be empty"
                    (_, value, expected) : _ -> (value, expected)
        forM_ cases $ \(label, value, expected) ->
            it ("shows " ++ label) $ shouldShow value expected
        it "showsPrec for Expr uses sample value" $ do
            showsPrec 0 sampleValue "" `shouldBe` sampleExpected
        it "showList for Expr uses sample value" $ do
            showList [sampleValue] "" `shouldBe` show [sampleValue]

-- | Test StringPart data type
stringPartSpec :: Spec
stringPartSpec = do
    it "SPText equals same value" $ do
        SPText "hello" `shouldBe` SPText "hello"

    it "SPText not equals different value" $ do
        SPText "hello" /= SPText "world" `shouldBe` True

    it "SPExpr equals same expression" $ do
        SPExpr (EInt 1) `shouldBe` SPExpr (EInt 1)

    it "SPExpr not equals different expression" $ do
        SPExpr (EInt 1) /= SPExpr (EInt 2) `shouldBe` True

    describe "Show instances" $ do
        let cases =
                [ ("SPText", SPText "hello", "SPText \"hello\"")
                , ("SPExpr", SPExpr (EInt 1), "SPExpr EInt 1")
                ]
            (sampleValue, sampleExpected) =
                case cases of
                    [] -> error "StringPart show cases should not be empty"
                    (_, value, expected) : _ -> (value, expected)
        forM_ cases $ \(label, value, expected) ->
            it ("shows " ++ label) $ shouldShow value expected
        it "showsPrec for StringPart uses sample value" $ do
            showsPrec 0 sampleValue "" `shouldBe` sampleExpected
        it "showList for StringPart uses sample value" $ do
            showList [sampleValue] "" `shouldBe` show [sampleValue]

-- | Test Stmt data type
stmtSpec :: Spec
stmtSpec = do
    it "creates SExpr statement" $ do
        let s = SExpr (EInt 42)
        s `shouldBe` SExpr (EInt 42)

    it "creates SPush statement" $ do
        let s = SPush (EInt 100)
        s `shouldBe` SPush (EInt 100)

    it "creates SAssign statement" $ do
        let s = SAssign TInt "x" (EInt 5)
        s `shouldBe` SAssign TInt "x" (EInt 5)

    it "creates SCompoundAssign statement (+=)" $ do
        let s = SCompoundAssign OpPlusEq "x" (EInt 1)
        s `shouldBe` SCompoundAssign OpPlusEq "x" (EInt 1)

    it "creates SCompoundAssign statement (-=)" $ do
        let s = SCompoundAssign OpMinusEq "y" (EInt 2)
        s `shouldBe` SCompoundAssign OpMinusEq "y" (EInt 2)

    it "creates SIf statement with single if block" $ do
        let s = SIf (EBool True) [SExpr (EInt 1)] [] Nothing
        s `shouldBe` SIf (EBool True) [SExpr (EInt 1)] [] Nothing

    it "creates SIf statement with if and else blocks" $ do
        let s = SIf (EVar "x") [SExpr (EInt 1)] [] (Just [SExpr (EInt 2)])
        s `shouldBe` SIf (EVar "x") [SExpr (EInt 1)] [] (Just [SExpr (EInt 2)])

    it "creates SIf statement with elif blocks" $ do
        let s = SIf (EVar "x") [SExpr (EInt 1)] [(EVar "y", [SExpr (EInt 2)])] Nothing
        s `shouldBe` SIf (EVar "x") [SExpr (EInt 1)] [(EVar "y", [SExpr (EInt 2)])] Nothing

    it "creates SLoopFor statement" $ do
        let s = SLoopFor "i" (EInt 0) (EInt 10) [SExpr (EVar "i")]
        s `shouldBe` SLoopFor "i" (EInt 0) (EInt 10) [SExpr (EVar "i")]

    it "creates SLoopForEach statement" $ do
        let s = SLoopForEach "ch" (EVar "msg") [SShow (EVar "ch")]
        s `shouldBe` SLoopForEach "ch" (EVar "msg") [SShow (EVar "ch")]

    it "creates SLoopWhile statement" $ do
        let s = SLoopWhile (EVar "x") [SExpr (EInt 1)]
        s `shouldBe` SLoopWhile (EVar "x") [SExpr (EInt 1)]

    it "creates SShow statement" $ do
        let s = SShow (EVar "result")
        s `shouldBe` SShow (EVar "result")

    it "creates SStop statement" $ do
        let s = SStop
        s `shouldBe` SStop

    it "creates SSkip statement" $ do
        let s = SSkip
        s `shouldBe` SSkip

    -- Eq and Show tests for Stmt
    it "SExpr equals same expression" $ do
        SExpr (EInt 42) `shouldBe` SExpr (EInt 42)

    it "SExpr not equals different expression" $ do
        SExpr (EInt 42) /= SExpr (EInt 43) `shouldBe` True

    it "SPush equals same expression" $ do
        SPush (EInt 10) `shouldBe` SPush (EInt 10)

    it "SAssign equals same assignment" $ do
        SAssign TInt "x" (EInt 5) `shouldBe` SAssign TInt "x" (EInt 5)

    it "SAssign not equals different type" $ do
        SAssign TInt "x" (EInt 5) /= SAssign TFloat "x" (EInt 5) `shouldBe` True

    it "SStop equals itself" $ do
        SStop `shouldBe` SStop

    it "SSkip equals itself" $ do
        SSkip `shouldBe` SSkip

    describe "Show instances" $ do
        let cases =
                [ ("SExpr", SExpr (EInt 42), "SExpr EInt 42")
                , ("SPush", SPush (EVar "value"), "SPush EVar \"value\"")
                , ("SAssign", SAssign TInt "x" (EInt 5), "SAssign TInt \"x\" EInt 5")
                ,
                    ( "SCompoundAssign"
                    , SCompoundAssign OpPlusEq "x" (EInt 1)
                    , "SCompoundAssign OpPlusEq \"x\" EInt 1"
                    )
                ,
                    ( "SIf"
                    , SIf
                        (EVar "cond")
                        [SExpr (EInt 1)]
                        [(EVar "alt", [SExpr (EInt 2)])]
                        (Just [SExpr (EInt 3)])
                    , "SIf EVar \"cond\" [SExpr EInt 1] [(EVar \"alt\",[SExpr EInt 2])] Just [SExpr EInt 3]"
                    )
                ,
                    ( "SLoopFor"
                    , SLoopFor "i" (EInt 0) (EInt 10) [SExpr (EVar "i")]
                    , "SLoopFor \"i\" EInt 0 EInt 10 [SExpr EVar \"i\"]"
                    )
                ,
                    ( "SLoopForEach"
                    , SLoopForEach "ch" (EVar "msg") [SShow (EVar "ch")]
                    , "SLoopForEach \"ch\" EVar \"msg\" [SShow EVar \"ch\"]"
                    )
                ,
                    ( "SLoopWhile"
                    , SLoopWhile (EBool True) [SSkip]
                    , "SLoopWhile EBool True [SSkip]"
                    )
                , ("SShow", SShow (EString "done"), "SShow EString \"done\"")
                , ("SStop", SStop, "SStop")
                , ("SSkip", SSkip, "SSkip")
                , ("SFree", SFree (EVar "ptr"), "SFree EVar \"ptr\"")
                ,
                    ( "SMemWrite"
                    , SMemWrite (EVar "ptr") (EInt 0) (EInt 1)
                    , "SMemWrite EVar \"ptr\" EInt 0 EInt 1"
                    )
                ]
            (sampleValue, sampleExpected) =
                case cases of
                    [] -> error "Stmt show cases should not be empty"
                    (_, value, expected) : _ -> (value, expected)
        forM_ cases $ \(label, value, expected) ->
            it ("shows " ++ label) $ shouldShow value expected
        it "showsPrec for Stmt uses sample value" $ do
            showsPrec 0 sampleValue "" `shouldBe` sampleExpected
        it "showList for Stmt uses sample value" $ do
            showList [sampleValue] "" `shouldBe` show [sampleValue]

-- | Test Function data type
functionSpec :: Spec
functionSpec = do
    it "creates function with no parameters" $ do
        let f =
                Function
                    { fName = "getValue"
                    , fParams = []
                    , fRetType = TInt
                    , fBody = [SExpr (EInt 42)]
                    }
        fName f `shouldBe` "getValue"
        fParams f `shouldBe` []
        fRetType f `shouldBe` TInt
        fBody f `shouldBe` [SExpr (EInt 42)]

    it "creates function with single parameter" $ do
        let f =
                Function
                    { fName = "double"
                    , fParams = [Param TInt "x"]
                    , fRetType = TInt
                    , fBody = [SExpr (EBinOp OMul (EVar "x") (EInt 2))]
                    }
        fName f `shouldBe` "double"
        length (fParams f) `shouldBe` 1
        fRetType f `shouldBe` TInt

    it "creates function with multiple parameters" $ do
        let f =
                Function
                    { fName = "add"
                    , fParams = [Param TInt "a", Param TInt "b"]
                    , fRetType = TInt
                    , fBody = [SExpr (EBinOp OAdd (EVar "a") (EVar "b"))]
                    }
        fName f `shouldBe` "add"
        length (fParams f) `shouldBe` 2
        fRetType f `shouldBe` TInt

    it "creates function with complex body" $ do
        let f =
                Function
                    { fName = "calculate"
                    , fParams = [Param TInt "x", Param TInt "y"]
                    , fRetType = TInt
                    , fBody =
                        [ SAssign TInt "result" (EBinOp OAdd (EVar "x") (EVar "y"))
                        , SExpr (EVar "result")
                        ]
                    }
        length (fBody f) `shouldBe` 2

    -- Eq and Show tests
    it "Function equals same function" $ do
        let f1 = Function "test" [] TInt [SExpr (EInt 42)]
            f2 = Function "test" [] TInt [SExpr (EInt 42)]
        f1 `shouldBe` f2

    it "Function not equals different name" $ do
        let f1 = Function "test1" [] TInt [SExpr (EInt 42)]
            f2 = Function "test2" [] TInt [SExpr (EInt 42)]
        f1 /= f2 `shouldBe` True

    it "Function not equals different return type" $ do
        let f1 = Function "test" [] TInt [SExpr (EInt 42)]
            f2 = Function "test" [] TFloat [SExpr (EInt 42)]
        f1 /= f2 `shouldBe` True

    let sampleFunction = Function "test" [] TInt [SExpr (EInt 42)]
        sampleFunctionStr = "Function { name = \"test\", params = [], retType = TInt, body = [SExpr EInt 42] }"
    it "shows Function" $ do
        shouldShow sampleFunction sampleFunctionStr
    it "showsPrec Function uses sample value" $ do
        showsPrec 0 sampleFunction "" `shouldBe` sampleFunctionStr
    it "showList Function uses sample value" $ do
        showList [sampleFunction] "" `shouldBe` show [sampleFunction]

-- | Test UnaryOp data type
unaryOpSpec :: Spec
unaryOpSpec = do
    it "creates UNeg operator" $ do
        let op = UNeg
        op `shouldBe` UNeg

    it "creates UNot operator" $ do
        let op = UNot
        op `shouldBe` UNot

    it "creates UPostInc operator" $ do
        let op = UPostInc 1
        op `shouldBe` UPostInc 1

    it "creates UPostDec operator" $ do
        let op = UPostDec 1
        op `shouldBe` UPostDec 1

    -- Eq and Show tests
    it "UNeg equals itself" $ do
        UNeg `shouldBe` UNeg

    it "UNeg not equals UNot" $ do
        UNeg /= UNot `shouldBe` True

    it "UPostInc 1 equals itself" $ do
        UPostInc 1 `shouldBe` UPostInc 1

    it "UPostInc not equals different count" $ do
        UPostInc 1 /= UPostInc 2 `shouldBe` True

    describe "Show instances" $ do
        let cases =
                [ ("UNeg", UNeg, "UNeg")
                , ("UNot", UNot, "UNot")
                , ("UPostInc", UPostInc 1, "UPostInc 1")
                , ("UPostDec", UPostDec 2, "UPostDec 2")
                ]
            (sampleValue, sampleExpected) =
                case cases of
                    [] -> error "UnaryOp show cases should not be empty"
                    (_, value, expected) : _ -> (value, expected)
        forM_ cases $ \(label, value, expected) ->
            it ("shows " ++ label) $ shouldShow value expected
        it "showsPrec for UnaryOp uses sample value" $ do
            showsPrec 0 sampleValue "" `shouldBe` sampleExpected
        it "showList for UnaryOp uses sample value" $ do
            showList [sampleValue] "" `shouldBe` show [sampleValue]

-- | Test CompoundOp data type
compoundOpSpec :: Spec
compoundOpSpec = do
    it "creates OpPlusEq operator" $ do
        let op = OpPlusEq
        op `shouldBe` OpPlusEq

    it "creates OpMinusEq operator" $ do
        let op = OpMinusEq
        op `shouldBe` OpMinusEq

    it "creates OpMulEq operator" $ do
        let op = OpMulEq
        op `shouldBe` OpMulEq

    it "creates OpDivEq operator" $ do
        let op = OpDivEq
        op `shouldBe` OpDivEq

    it "creates OpModEq operator" $ do
        let op = OpModEq
        op `shouldBe` OpModEq

    -- Eq and Show tests
    it "OpPlusEq equals itself" $ do
        OpPlusEq `shouldBe` OpPlusEq

    it "OpPlusEq not equals OpMinusEq" $ do
        OpPlusEq /= OpMinusEq `shouldBe` True

    it "OpMulEq equals itself" $ do
        OpMulEq `shouldBe` OpMulEq

    it "OpDivEq equals itself" $ do
        OpDivEq `shouldBe` OpDivEq

    describe "Show instances" $ do
        let cases =
                [ ("OpPlusEq", OpPlusEq, "OpPlusEq")
                , ("OpMinusEq", OpMinusEq, "OpMinusEq")
                , ("OpMulEq", OpMulEq, "OpMulEq")
                , ("OpDivEq", OpDivEq, "OpDivEq")
                , ("OpModEq", OpModEq, "OpModEq")
                ]
            (sampleValue, sampleExpected) =
                case cases of
                    [] -> error "CompoundOp show cases should not be empty"
                    (_, value, expected) : _ -> (value, expected)
        forM_ cases $ \(label, value, expected) ->
            it ("shows " ++ label) $ shouldShow value expected
        it "showsPrec for CompoundOp uses sample value" $ do
            showsPrec 0 sampleValue "" `shouldBe` sampleExpected
        it "showList for CompoundOp uses sample value" $ do
            showList [sampleValue] "" `shouldBe` show [sampleValue]

-- | Test Import data type
importSpec :: Spec
importSpec = do
    it "creates ImportSpecific with single import" $ do
        let imp = ImportSpecific ["func1"] "file.uwu"
        imp `shouldBe` ImportSpecific ["func1"] "file.uwu"

    it "creates ImportSpecific with multiple imports" $ do
        let imp = ImportSpecific ["func1", "func2", "func3"] "lib.uwu"
        imp `shouldBe` ImportSpecific ["func1", "func2", "func3"] "lib.uwu"

    it "creates ImportAll" $ do
        let imp = ImportAll "file.uwu"
        imp `shouldBe` ImportAll "file.uwu"

    -- Eq and Show tests
    it "ImportSpecific equals same imports" $ do
        ImportSpecific ["func1"] "file.uwu" `shouldBe` ImportSpecific ["func1"] "file.uwu"

    it "ImportSpecific not equals different functions" $ do
        ImportSpecific ["func1"] "file.uwu" /= ImportSpecific ["func2"] "file.uwu" `shouldBe` True

    it "ImportAll equals same file" $ do
        ImportAll "file.uwu" `shouldBe` ImportAll "file.uwu"

    it "ImportAll not equals different file" $ do
        ImportAll "file1.uwu" /= ImportAll "file2.uwu" `shouldBe` True

    describe "Show instances" $ do
        let cases =
                [
                    ( "ImportSpecific"
                    , ImportSpecific ["func1"] "file.uwu"
                    , "ImportSpecific [\"func1\"] from \"file.uwu\""
                    )
                , ("ImportAll", ImportAll "file.uwu", "ImportAll from \"file.uwu\"")
                ]
            (sampleValue, sampleExpected) =
                case cases of
                    [] -> error "Import show cases should not be empty"
                    (_, value, expected) : _ -> (value, expected)
        forM_ cases $ \(label, value, expected) ->
            it ("shows " ++ label) $ shouldShow value expected
        it "showsPrec for Import uses sample value" $ do
            showsPrec 0 sampleValue "" `shouldBe` sampleExpected
        it "showList for Import uses sample value" $ do
            showList [sampleValue] "" `shouldBe` show [sampleValue]

-- | Test Param data type
paramSpec :: Spec
paramSpec = do
    it "creates parameter with int type" $ do
        let p = Param TInt "x"
        paramType p `shouldBe` TInt
        paramName p `shouldBe` "x"

    it "creates parameter with string type" $ do
        let p = Param TString "name"
        paramType p `shouldBe` TString
        paramName p `shouldBe` "name"

    it "creates parameter with bool type" $ do
        let p = Param TBool "flag"
        paramType p `shouldBe` TBool
        paramName p `shouldBe` "flag"

    it "creates parameter with list type" $ do
        let p = Param (TList [TInt]) "numbers"
        paramType p `shouldBe` TList [TInt]
        paramName p `shouldBe` "numbers"

    -- Eq and Show tests
    it "Param equals same parameter" $ do
        Param TInt "x" `shouldBe` Param TInt "x"

    it "Param not equals different type" $ do
        Param TInt "x" /= Param TFloat "x" `shouldBe` True

    it "Param not equals different name" $ do
        Param TInt "x" /= Param TInt "y" `shouldBe` True

    it "Param TString equals itself" $ do
        Param TString "name" `shouldBe` Param TString "name"

    describe "Show instances" $ do
        let cases =
                [ ("Param TInt", Param TInt "x", "Param TInt \"x\"")
                , ("Param TString", Param TString "name", "Param TString \"name\"")
                ]
            (sampleValue, sampleExpected) =
                case cases of
                    [] -> error "Param show cases should not be empty"
                    (_, value, expected) : _ -> (value, expected)
        forM_ cases $ \(label, value, expected) ->
            it ("shows " ++ label) $ shouldShow value expected
        it "showsPrec for Param uses sample value" $ do
            showsPrec 0 sampleValue "" `shouldBe` sampleExpected
        it "showList for Param uses sample value" $ do
            showList [sampleValue] "" `shouldBe` show [sampleValue]

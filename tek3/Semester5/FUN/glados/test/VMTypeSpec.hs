{-
-- EPITECH PROJECT, 2025
-- GLaDOS
-- File description:
-- VMTypeSpec - Tests for VM.Type Eq and Show instances
-- See TEST_DOCUMENTATION.md for detailed test purpose
-}

module VMTypeSpec (spec) where

import           Control.Monad (forM_)
import           Test.Hspec
import           Util.List     (mkRuntimeList)
import           Util.String   (mkRuntimeString)
import           VM.Type

shouldShow :: (Show a) => a -> String -> Expectation
shouldShow value expected = show value `shouldBe` expected

spec :: Spec
spec = do
    -- ========================================================================
    -- VALUE EQ TESTS
    -- ========================================================================
    describe "Value - Eq instances" $ do
        it "VInt equals same value" $ do
            VInt 42 `shouldBe` VInt 42

        it "VInt not equals different value" $ do
            VInt 42 /= VInt 43 `shouldBe` True

        it "VFloat equals same value" $ do
            VFloat 3.14 `shouldBe` VFloat 3.14

        it "VFloat not equals different value" $ do
            VFloat 3.14 /= VFloat 3.15 `shouldBe` True

        it "VBool True equals True" $ do
            VBool True `shouldBe` VBool True

        it "VBool False equals False" $ do
            VBool False `shouldBe` VBool False

        it "VBool True not equals False" $ do
            VBool True /= VBool False `shouldBe` True

        it "VChar equals same char" $ do
            VChar 'a' `shouldBe` VChar 'a'

        it "VChar not equals different char" $ do
            VChar 'a' /= VChar 'b' `shouldBe` True

        it "VString equals same string" $ do
            VString (mkRuntimeString "hello") `shouldBe` VString (mkRuntimeString "hello")

        it "VString not equals different string" $ do
            VString (mkRuntimeString "hello") /= VString (mkRuntimeString "world") `shouldBe` True

        it "VString empty equals empty" $ do
            VString (mkRuntimeString "") `shouldBe` VString (mkRuntimeString "")

        it "VList equals same elements" $ do
            VList (mkRuntimeList [VInt 1, VInt 2, VInt 3]) `shouldBe` VList (mkRuntimeList [VInt 1, VInt 2, VInt 3])

        it "VList not equals different elements" $ do
            VList (mkRuntimeList [VInt 1, VInt 2]) /= VList (mkRuntimeList [VInt 1, VInt 3]) `shouldBe` True

        it "VList empty equals empty" $ do
            VList (mkRuntimeList []) `shouldBe` VList (mkRuntimeList [])

        it "VList nested equals same nested" $ do
            VList
                ( mkRuntimeList
                    [ VList (mkRuntimeList [VInt 1])
                    , VList (mkRuntimeList [VInt 2])
                    ]
                )
                `shouldBe` VList
                    ( mkRuntimeList
                        [ VList (mkRuntimeList [VInt 1])
                        , VList (mkRuntimeList [VInt 2])
                        ]
                    )

        it "VFunc equals same params and body" $ do
            VFunc ["x", "y"] [IPush (VInt 1), ICall] `shouldBe` VFunc ["x", "y"] [IPush (VInt 1), ICall]

        it "VFunc not equals different params" $ do
            VFunc ["x"] [IPush (VInt 1)] /= VFunc ["y"] [IPush (VInt 1)] `shouldBe` True

        it "VFunc not equals different body" $ do
            VFunc ["x"] [IPush (VInt 1)] /= VFunc ["x"] [IPush (VInt 2)] `shouldBe` True

        it "VOp equals same operator" $ do
            VOp OAdd `shouldBe` VOp OAdd

        it "VOp not equals different operator" $ do
            VOp OAdd /= VOp OSub `shouldBe` True

        it "VNothing equals VNothing" $ do
            VNothing `shouldBe` VNothing

        it "VInt not equals VBool" $ do
            VInt 1 /= VBool True `shouldBe` True

        it "VInt not equals VString" $ do
            VInt 42 /= VString (mkRuntimeString "42") `shouldBe` True

        it "VList not equals VFunc" $ do
            VList (mkRuntimeList [VInt 1]) /= VFunc [] [] `shouldBe` True

    -- ========================================================================
    -- VALUE SHOW TESTS
    -- ========================================================================
    describe "RuntimeString - Eq instances" $ do
        it "mkRuntimeString equals identical content" $ do
            mkRuntimeString "hello" `shouldBe` mkRuntimeString "hello"

        it "mkRuntimeString not equals different content" $ do
            mkRuntimeString "hello" /= mkRuntimeString "world" `shouldBe` True

    describe "Value - Show instances" $ do
        let helloStr = mkRuntimeString "hello"
            emptyStr = mkRuntimeString ""
            intList = mkRuntimeList [VInt 1, VInt 2]
            nestedList =
                mkRuntimeList
                    [ VList (mkRuntimeList [VInt 1])
                    , VBool False
                    ]
            pointerValue = Pointer 1
            funcValue = VFunc ["x"] [IPush (VInt 1), ICall]
            cases =
                [ ("VInt", VInt 42, "VInt 42")
                , ("VInt negative", VInt (-5), "VInt (-5)")
                , ("VFloat", VFloat 3.14, "VFloat 3.14")
                , ("VBool True", VBool True, "VBool True")
                , ("VBool False", VBool False, "VBool False")
                , ("VChar", VChar 'a', "VChar 'a'")
                , ("VChar newline", VChar '\n', "VChar '\\n'")
                , ("VString hello", VString helloStr, "VString \"hello\"")
                , ("VString empty", VString emptyStr, "VString \"\"")
                , ("VList ints", VList intList, "VList [VInt 1,VInt 2]")
                , ("VList nested", VList nestedList, "VList [VList [VInt 1],VBool False]")
                , ("VFunc", funcValue, "VFunc [\"x\"] [IPush (VInt 1),ICall]")
                , ("VOp", VOp OAdd, "VOp OAdd")
                , ("VPointer", VPointer pointerValue, "VPointer ptr@1")
                , ("VNothing", VNothing, "VNothing")
                ]
            sampleValue = VInt 0
        forM_ cases $ \(label, value, expected) ->
            it ("shows " ++ label) $ shouldShow value expected
        it "showsPrec for Value uses sample value" $ do
            showsPrec 0 sampleValue "" `shouldBe` "VInt 0"
        it "showList for Value uses sample value" $ do
            showList [sampleValue] "" `shouldBe` "[VInt 0]"

    describe "RuntimeString - Show instances" $ do
        let cases =
                [ ("hello", mkRuntimeString "hello", "\"hello\"")
                , ("empty", mkRuntimeString "", "\"\"")
                ]
            sampleValue = mkRuntimeString "sample"
        forM_ cases $ \(label, value, expected) ->
            it ("shows " ++ label) $ shouldShow value expected
        it "showsPrec for RuntimeString uses sample value" $ do
            showsPrec 0 sampleValue "" `shouldBe` "\"sample\""
        it "showList for RuntimeString uses sample value" $ do
            showList [sampleValue] "" `shouldBe` "[\"sample\"]"

    describe "RuntimeList - Eq instances" $ do
        it "mkRuntimeList equals identical values" $ do
            mkRuntimeList [VInt 1, VInt 2] `shouldBe` mkRuntimeList [VInt 1, VInt 2]

        it "mkRuntimeList not equals different sizes" $ do
            mkRuntimeList [VInt 1] /= mkRuntimeList [VInt 1, VInt 2] `shouldBe` True

    describe "RuntimeList - Show instances" $ do
        let cases =
                [ ("ints", mkRuntimeList [VInt 1, VInt 2], "[VInt 1,VInt 2]")
                , ("empty", mkRuntimeList [], "[]")
                ]
            sampleValue = mkRuntimeList [VBool True]
        forM_ cases $ \(label, value, expected) ->
            it ("shows " ++ label) $ shouldShow value expected
        it "showsPrec for RuntimeList uses sample value" $ do
            showsPrec 0 sampleValue "" `shouldBe` "[VBool True]"
        it "showList for RuntimeList uses sample value" $ do
            showList [sampleValue] "" `shouldBe` "[[VBool True]]"

    -- ========================================================================
    -- INSTRUCTION EQ TESTS
    -- ========================================================================
    describe "Instruction - Eq instances" $ do
        it "IPush equals same value" $ do
            IPush (VInt 42) `shouldBe` IPush (VInt 42)

        it "IPush not equals different value" $ do
            IPush (VInt 42) /= IPush (VInt 43) `shouldBe` True

        it "IPushArg equals same index" $ do
            IPushArg 0 `shouldBe` IPushArg 0

        it "IPushArg not equals different index" $ do
            IPushArg 0 /= IPushArg 1 `shouldBe` True

        it "IPushVar equals same var" $ do
            IPushVar "x" `shouldBe` IPushVar "x"

        it "IPushVar not equals different var" $ do
            IPushVar "x" /= IPushVar "y" `shouldBe` True

        it "ISetVar equals same var" $ do
            ISetVar "x" `shouldBe` ISetVar "x"

        it "ISetVar not equals different var" $ do
            ISetVar "x" /= ISetVar "y" `shouldBe` True

        it "ICall equals ICall" $ do
            ICall `shouldBe` ICall

        it "ICallFunc equals same func" $ do
            ICallFunc "add" `shouldBe` ICallFunc "add"

        it "ICallFunc not equals different func" $ do
            ICallFunc "add" /= ICallFunc "sub" `shouldBe` True

        it "IRet equals IRet" $ do
            IRet `shouldBe` IRet

        it "IJumpIfFalse equals same offset" $ do
            IJumpIfFalse 5 `shouldBe` IJumpIfFalse 5

        it "IJumpIfFalse not equals different offset" $ do
            IJumpIfFalse 5 /= IJumpIfFalse 6 `shouldBe` True

        it "IJump equals same offset" $ do
            IJump 10 `shouldBe` IJump 10

        it "IJump not equals different offset" $ do
            IJump 10 /= IJump 11 `shouldBe` True

        it "IPush not equals IPushArg" $ do
            IPush (VInt 1) /= IPushArg 0 `shouldBe` True

        it "IPushVar not equals ISetVar" $ do
            IPushVar "x" /= ISetVar "x" `shouldBe` True

        it "ICall not equals IRet" $ do
            ICall /= IRet `shouldBe` True

        it "IJump not equals IJumpIfFalse" $ do
            IJump 5 /= IJumpIfFalse 5 `shouldBe` True

    -- ========================================================================
    -- INSTRUCTION SHOW TESTS
    -- ========================================================================
    describe "Instruction - Show instances" $ do
        let cases =
                [ ("IPush", IPush (VInt 42), "IPush (VInt 42)")
                , ("IPushArg", IPushArg 0, "IPushArg 0")
                , ("IPushVar", IPushVar "x", "IPushVar \"x\"")
                , ("ISetVar", ISetVar "x", "ISetVar \"x\"")
                , ("ICall", ICall, "ICall")
                , ("ICallFunc", ICallFunc "add", "ICallFunc \"add\"")
                , ("IRet", IRet, "IRet")
                , ("IJumpIfFalse", IJumpIfFalse 5, "IJumpIfFalse 5")
                , ("IJump", IJump 10, "IJump 10")
                , ("IPrint", IPrint, "IPrint")
                , ("IIndex", IIndex, "IIndex")
                , ("IBuildList", IBuildList 3, "IBuildList 3")
                , ("IGetLen", IGetLen, "IGetLen")
                , ("IToString", IToString, "IToString")
                , ("IMalloc", IMalloc, "IMalloc")
                , ("IFree", IFree, "IFree")
                , ("IMemRead", IMemRead, "IMemRead")
                , ("IMemWrite", IMemWrite, "IMemWrite")
                , ("IMemSize", IMemSize, "IMemSize")
                , ("IDebugLoc", IDebugLoc 12, "IDebugLoc 12")
                ]
            sampleInstruction = IPushArg 1
        forM_ cases $ \(label, instr, expected) ->
            it ("shows " ++ label) $ shouldShow instr expected
        it "showsPrec for Instruction uses sample value" $ do
            showsPrec 0 sampleInstruction "" `shouldBe` "IPushArg 1"
        it "showList for Instruction uses sample value" $ do
            showList [sampleInstruction] "" `shouldBe` "[IPushArg 1]"

    -- ========================================================================
    -- OPERATOR EQ TESTS
    -- ========================================================================
    describe "Operator - Eq instances" $ do
        it "OAdd equals OAdd" $ do
            OAdd `shouldBe` OAdd

        it "OSub equals OSub" $ do
            OSub `shouldBe` OSub

        it "OMul equals OMul" $ do
            OMul `shouldBe` OMul

        it "ODiv equals ODiv" $ do
            ODiv `shouldBe` ODiv

        it "OMod equals OMod" $ do
            OMod `shouldBe` OMod

        it "OEq equals OEq" $ do
            OEq `shouldBe` OEq

        it "ONotEq equals ONotEq" $ do
            ONotEq `shouldBe` ONotEq

        it "OLess equals OLess" $ do
            OLess `shouldBe` OLess

        it "OLessEq equals OLessEq" $ do
            OLessEq `shouldBe` OLessEq

        it "OGreater equals OGreater" $ do
            OGreater `shouldBe` OGreater

        it "OGreaterEq equals OGreaterEq" $ do
            OGreaterEq `shouldBe` OGreaterEq

        it "OAnd equals OAnd" $ do
            OAnd `shouldBe` OAnd

        it "OOr equals OOr" $ do
            OOr `shouldBe` OOr

        it "ONot equals ONot" $ do
            ONot `shouldBe` ONot

        it "OAdd not equals OSub" $ do
            OAdd /= OSub `shouldBe` True

        it "OAnd not equals OOr" $ do
            OAnd /= OOr `shouldBe` True

    -- ========================================================================
    -- OPERATOR SHOW TESTS
    -- ========================================================================
    describe "Operator - Show instances" $ do
        let cases =
                [ ("OAdd", OAdd, "OAdd")
                , ("OSub", OSub, "OSub")
                , ("OMul", OMul, "OMul")
                , ("ODiv", ODiv, "ODiv")
                , ("OMod", OMod, "OMod")
                , ("OEq", OEq, "OEq")
                , ("ONotEq", ONotEq, "ONotEq")
                , ("OLess", OLess, "OLess")
                , ("OLessEq", OLessEq, "OLessEq")
                , ("OGreater", OGreater, "OGreater")
                , ("OGreaterEq", OGreaterEq, "OGreaterEq")
                , ("OAnd", OAnd, "OAnd")
                , ("OOr", OOr, "OOr")
                , ("ONot", ONot, "ONot")
                ]
            sampleOperator = OAdd
        forM_ cases $ \(label, op, expected) ->
            it ("shows " ++ label) $ shouldShow op expected
        it "showsPrec for Operator uses sample value" $ do
            showsPrec 0 sampleOperator "" `shouldBe` "OAdd"
        it "showList for Operator uses sample value" $ do
            showList [sampleOperator] "" `shouldBe` "[OAdd]"

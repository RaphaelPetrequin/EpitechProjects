{-
-- EPITECH PROJECT, 2025
-- GLaDOS
-- File description:
-- UtilStringSpec - Tests for Util.String module
-- See TEST_DOCUMENTATION.md for detailed test purpose
-}

module UtilStringSpec (spec) where

import           Test.Hspec
import           Util.String (appendCharLeft, appendCharRight,
                              appendRuntimeStrings, divideRuntimeString,
                              mkRuntimeString, removeCharOccurrences,
                              removeSubstring, repeatRuntimeString,
                              runtimeContent, runtimeLength)

spec :: Spec
spec = do
    describe "Util.String - mkRuntimeString" $ do
        it "creates empty string" $ do
            let str = mkRuntimeString ""
            runtimeLength str `shouldBe` 0

        it "creates single-character string" $ do
            let str = mkRuntimeString "a"
            runtimeLength str `shouldBe` 1

        it "creates multi-character string" $ do
            let str = mkRuntimeString "hello"
            runtimeLength str `shouldBe` 5

        it "creates string with spaces" $ do
            let str = mkRuntimeString "hello world"
            runtimeLength str `shouldBe` 11

    describe "Util.String - runtimeContent" $ do
        it "extracts content from empty string" $ do
            let str = mkRuntimeString ""
            runtimeContent str `shouldBe` ""

        it "extracts content from single-character string" $ do
            let str = mkRuntimeString "x"
            runtimeContent str `shouldBe` "x"

        it "extracts content from multi-character string" $ do
            let str = mkRuntimeString "hello"
            runtimeContent str `shouldBe` "hello"

    describe "Util.String - runtimeLength" $ do
        it "returns zero for empty string" $ do
            let str = mkRuntimeString ""
            runtimeLength str `shouldBe` 0

        it "returns correct length for various sizes" $ do
            runtimeLength (mkRuntimeString "") `shouldBe` 0
            runtimeLength (mkRuntimeString "a") `shouldBe` 1
            runtimeLength (mkRuntimeString "ab") `shouldBe` 2
            runtimeLength (mkRuntimeString "hello") `shouldBe` 5

    describe "Util.String - appendRuntimeStrings" $ do
        it "appends two empty strings" $ do
            let str1 = mkRuntimeString ""
                str2 = mkRuntimeString ""
                result = appendRuntimeStrings str1 str2
            runtimeContent result `shouldBe` ""
            runtimeLength result `shouldBe` 0

        it "appends empty to non-empty" $ do
            let str1 = mkRuntimeString "hello"
                str2 = mkRuntimeString ""
                result = appendRuntimeStrings str1 str2
            runtimeContent result `shouldBe` "hello"
            runtimeLength result `shouldBe` 5

        it "appends non-empty to empty" $ do
            let str1 = mkRuntimeString ""
                str2 = mkRuntimeString "world"
                result = appendRuntimeStrings str1 str2
            runtimeContent result `shouldBe` "world"
            runtimeLength result `shouldBe` 5

        it "appends two non-empty strings" $ do
            let str1 = mkRuntimeString "hello"
                str2 = mkRuntimeString " world"
                result = appendRuntimeStrings str1 str2
            runtimeContent result `shouldBe` "hello world"
            runtimeLength result `shouldBe` 11

    describe "Util.String - appendCharRight" $ do
        it "appends character to empty string" $ do
            let str = mkRuntimeString ""
                result = appendCharRight str 'x'
            runtimeContent result `shouldBe` "x"
            runtimeLength result `shouldBe` 1

        it "appends character to non-empty string" $ do
            let str = mkRuntimeString "hello"
                result = appendCharRight str '!'
            runtimeContent result `shouldBe` "hello!"
            runtimeLength result `shouldBe` 6

    describe "Util.String - appendCharLeft" $ do
        it "prepends character to empty string" $ do
            let str = mkRuntimeString ""
                result = appendCharLeft 'x' str
            runtimeContent result `shouldBe` "x"
            runtimeLength result `shouldBe` 1

        it "prepends character to non-empty string" $ do
            let str = mkRuntimeString "hello"
                result = appendCharLeft '>' str
            runtimeContent result `shouldBe` ">hello"
            runtimeLength result `shouldBe` 6

    describe "Util.String - repeatRuntimeString" $ do
        it "repeats zero times" $ do
            let str = mkRuntimeString "abc"
                result = repeatRuntimeString str 0
            runtimeContent result `shouldBe` ""
            runtimeLength result `shouldBe` 0

        it "repeats one time" $ do
            let str = mkRuntimeString "abc"
                result = repeatRuntimeString str 1
            runtimeContent result `shouldBe` "abc"
            runtimeLength result `shouldBe` 3

        it "repeats multiple times" $ do
            let str = mkRuntimeString "ab"
                result = repeatRuntimeString str 3
            runtimeContent result `shouldBe` "ababab"
            runtimeLength result `shouldBe` 6

        it "repeats empty string" $ do
            let str = mkRuntimeString ""
                result = repeatRuntimeString str 5
            runtimeContent result `shouldBe` ""
            runtimeLength result `shouldBe` 0

    describe "Util.String - removeSubstring" $ do
        it "removes substring from middle" $ do
            let source = mkRuntimeString "hello world"
                sub = mkRuntimeString " world"
                result = removeSubstring source sub
            runtimeContent result `shouldBe` "hello"

        it "removes non-existent substring" $ do
            let source = mkRuntimeString "hello"
                sub = mkRuntimeString "xyz"
                result = removeSubstring source sub
            runtimeContent result `shouldBe` "hello"

        it "removes empty substring" $ do
            let source = mkRuntimeString "hello"
                sub = mkRuntimeString ""
                result = removeSubstring source sub
            runtimeContent result `shouldBe` "hello"

    describe "Util.String - removeCharOccurrences" $ do
        it "removes all occurrences of character" $ do
            let str = mkRuntimeString "banana"
                result = removeCharOccurrences str 'a'
            runtimeContent result `shouldBe` "bnn"

        it "removes when no occurrences" $ do
            let str = mkRuntimeString "hello"
                result = removeCharOccurrences str 'z'
            runtimeContent result `shouldBe` "hello"

        it "removes from empty string" $ do
            let str = mkRuntimeString ""
                result = removeCharOccurrences str 'a'
            runtimeContent result `shouldBe` ""

    describe "Util.String - divideRuntimeString" $ do
        it "divides at position zero" $ do
            let str = mkRuntimeString "hello"
                result = divideRuntimeString str 0
            runtimeContent result `shouldBe` ""

        it "divides at middle position" $ do
            let str = mkRuntimeString "hello"
                result = divideRuntimeString str 2
            runtimeContent result `shouldBe` "he"

        it "divides at end position" $ do
            let str = mkRuntimeString "hello"
                result = divideRuntimeString str 5
            runtimeContent result `shouldBe` "h"

        it "divides beyond end position" $ do
            let str = mkRuntimeString "hi"
                result = divideRuntimeString str 10
            runtimeContent result `shouldBe` ""

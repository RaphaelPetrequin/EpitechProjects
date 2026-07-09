{-
-- EPITECH PROJECT, 2025
-- GLaDOS
-- File description:
-- UtilListSpec - Tests for Util.List module
-- See TEST_DOCUMENTATION.md for detailed test purpose
-}

module UtilListSpec (spec) where

import           Test.Hspec
import           Util.List   (appendRuntimeLists, mkRuntimeList,
                              runtimeListItems, runtimeListLength)
import           Util.String (mkRuntimeString)
import           VM.Type     (Value (..))

spec :: Spec
spec = do
    describe "Util.List - mkRuntimeList" $ do
        it "creates empty list" $ do
            let list = mkRuntimeList []
            runtimeListLength list `shouldBe` 0

        it "creates single-element list" $ do
            let list = mkRuntimeList [VInt 42]
            runtimeListLength list `shouldBe` 1

        it "creates multi-element list with correct length" $ do
            let list = mkRuntimeList [VInt 1, VInt 2, VInt 3]
            runtimeListLength list `shouldBe` 3

        it "creates list with mixed types" $ do
            let list = mkRuntimeList [VInt 42, VBool True, VString (mkRuntimeString "hi")]
            runtimeListLength list `shouldBe` 3

    describe "Util.List - runtimeListItems" $ do
        it "extracts items from empty list" $ do
            let list = mkRuntimeList []
            runtimeListItems list `shouldBe` []

        it "extracts items from single-element list" $ do
            let list = mkRuntimeList [VInt 42]
            runtimeListItems list `shouldBe` [VInt 42]

        it "extracts all items from multi-element list" $ do
            let values = [VInt 1, VInt 2, VInt 3]
                list = mkRuntimeList values
            runtimeListItems list `shouldBe` values

    describe "Util.List - runtimeListLength" $ do
        it "returns zero for empty list" $ do
            let list = mkRuntimeList []
            runtimeListLength list `shouldBe` 0

        it "returns correct length for various sizes" $ do
            runtimeListLength (mkRuntimeList []) `shouldBe` 0
            runtimeListLength (mkRuntimeList [VInt 1]) `shouldBe` 1
            runtimeListLength (mkRuntimeList [VInt 1, VInt 2]) `shouldBe` 2
            runtimeListLength (mkRuntimeList (replicate 100 (VInt 0))) `shouldBe` 100

    describe "Util.List - appendRuntimeLists" $ do
        it "appends two empty lists" $ do
            let list1 = mkRuntimeList []
                list2 = mkRuntimeList []
                result = appendRuntimeLists list1 list2
            runtimeListLength result `shouldBe` 0

        it "appends empty to non-empty" $ do
            let list1 = mkRuntimeList [VInt 1, VInt 2]
                list2 = mkRuntimeList []
                result = appendRuntimeLists list1 list2
            runtimeListLength result `shouldBe` 2
            runtimeListItems result `shouldBe` [VInt 1, VInt 2]

        it "appends non-empty to empty" $ do
            let list1 = mkRuntimeList []
                list2 = mkRuntimeList [VInt 3, VInt 4]
                result = appendRuntimeLists list1 list2
            runtimeListLength result `shouldBe` 2
            runtimeListItems result `shouldBe` [VInt 3, VInt 4]

        it "appends two non-empty lists" $ do
            let list1 = mkRuntimeList [VInt 1, VInt 2]
                list2 = mkRuntimeList [VInt 3, VInt 4]
                result = appendRuntimeLists list1 list2
            runtimeListLength result `shouldBe` 4
            runtimeListItems result `shouldBe` [VInt 1, VInt 2, VInt 3, VInt 4]

        it "preserves length in chained appends" $ do
            let list1 = mkRuntimeList [VInt 1]
                list2 = mkRuntimeList [VInt 2]
                list3 = mkRuntimeList [VInt 3]
                result = appendRuntimeLists (appendRuntimeLists list1 list2) list3
            runtimeListLength result `shouldBe` 3

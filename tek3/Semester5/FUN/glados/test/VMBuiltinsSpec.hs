{-
-- EPITECH PROJECT, 2025
-- GLaDOS
-- File description:
-- VMBuiltinsSpec - Tests for VM.Builtins module
-- See TEST_DOCUMENTATION.md for detailed test purpose
-}
{-# LANGUAGE LambdaCase #-}

module VMBuiltinsSpec (spec) where

import qualified Data.Map.Strict as Map
import           Test.Hspec
import           VM.Builtins
import           VM.Type

spec :: Spec
spec = do
    describe "VM.Builtins - builtinEnv" $ do
        it "contains builtin functions" $ do
            let env = builtinEnv
            Map.size env `shouldSatisfy` (> 0)

        it "contains len function" $ do
            let env = builtinEnv
            Map.lookup "len" env
                `shouldSatisfy` ( \case
                                    Just (VFunc _ _) -> True
                                    _ -> False
                                )

    describe "VM.Builtins - withBuiltins" $ do
        it "merges empty environment with builtins" $ do
            let userEnv = Map.empty
                result = withBuiltins userEnv
            Map.size result `shouldBe` Map.size builtinEnv

        it "preserves builtins in merged environment" $ do
            let userEnv = Map.empty
                result = withBuiltins userEnv
            Map.lookup "len" result
                `shouldSatisfy` ( \case
                                    Just (VFunc _ _) -> True
                                    _ -> False
                                )

        it "preserves user functions in merged environment" $ do
            let userEnv = Map.singleton "myFunc" (VInt 42)
                result = withBuiltins userEnv
            Map.lookup "myFunc" result `shouldBe` Just (VInt 42)

        it "user functions coexist with builtins" $ do
            let userEnv = Map.singleton "custom" (VString (RuntimeString "" 0))
                result = withBuiltins userEnv
            Map.size result `shouldBe` Map.size userEnv + Map.size builtinEnv

    describe "VM.Builtins - builtinLen" $ do
        it "is a function value" $ do
            let env = builtinEnv
            case Map.lookup "len" env of
                Just (VFunc params _) -> length params `shouldBe` 1
                _                     -> fail "len should be a VFunc"

        it "function takes one parameter" $ do
            let env = builtinEnv
            case Map.lookup "len" env of
                Just (VFunc params _) -> length params `shouldBe` 1
                _                     -> fail "len should have parameters"

        it "function has instruction body" $ do
            let env = builtinEnv
            case Map.lookup "len" env of
                Just (VFunc _ insts) -> null insts `shouldBe` False
                _                    -> fail "len should have instructions"

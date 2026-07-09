{-
-- EPITECH PROJECT, 2025
-- wolfram
-- File description:
-- ArgsParserSpec
-}

module ArgsParserSpec (spec) where

import Test.Hspec
import GetOpts
import Config

spec :: Spec
spec = do
  describe "getOpts" $ do
    it "parses a valid --rule argument" $
      getOpts defaultConf ["--rule", "30"] `shouldBe` Just (defaultConf { rule = Just 30 })

    it "fails when --rule is missing" $
      getOpts defaultConf ["--start", "10"] `shouldBe` Nothing

    it "parses multiple valid arguments" $
      getOpts defaultConf ["--rule", "90", "--start", "5", "--window", "100"]
        `shouldBe` Just (defaultConf { rule = Just 90, start = 5, window = 100 })

    it "fails when an invalid argument is passed" $
      getOpts defaultConf ["--invalidFlag", "10"] `shouldBe` Nothing

    it "fails when an invalid value is provided for a flag" $
      getOpts defaultConf ["--rule", "invalid"] `shouldBe` Nothing

    it "fails when an invalid value is provided for lines" $
      getOpts defaultConf ["--lines", "-1"] `shouldBe` Nothing

    it "fails when an invalid value is provided for start" $
      getOpts defaultConf ["--start", "-1"] `shouldBe` Nothing

    it "fails when an invalid value is provided for window" $
      getOpts defaultConf ["--window", "-1"] `shouldBe` Nothing

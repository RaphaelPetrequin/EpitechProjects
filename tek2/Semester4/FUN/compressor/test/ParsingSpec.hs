{-
-- EPITECH PROJECT, 2025
-- compressor
-- File description:
-- ParsingSpec
-}

module ParsingSpec (spec) where

import Test.Hspec
import GetOpts
import Config

spec :: Spec
spec = do
  describe "getOpts" $ do
    it "parses valids opts arguments" $
      getOpts ["-n", "2", "-l", "6.9", "-f", "in.txt"] `shouldBe` Just (Options {numColors = 2, limit = 6.9, fPath = "in.txt", iPath = ""})

    it "parses valids opts arguments [BONUS]" $
      getOpts ["-n", "2", "-l", "6.9", "-i", "littleimage.png"] `shouldBe` Just (Options {numColors = 2, limit = 6.9, fPath = "", iPath = "littleimage.png"})

    it "parses invalids opts arguments [BONUS]" $
      getOpts ["-n", "2", "-l", "6.9", "-f", "in.txt", "-i", "littleimage.png"] `shouldBe` Nothing

    it "fails when -n is missing" $
      getOpts ["-l", "6.9", "-f", "in.txt"] `shouldBe` Nothing

    it "fails when -l is missing" $
      getOpts ["-n", "2", "-f", "in.txt"] `shouldBe` Nothing

    it "fails when -f is missing" $
      getOpts ["-n", "2", "-l", "6.9"] `shouldBe` Nothing

    it "fails when -n is wrong" $
      getOpts ["-n", "6.9", "-l", "6.9", "-f", "in.txt"] `shouldBe` Nothing

    it "fails when -l is wrong" $
      getOpts ["-n", "2", "-l", "in.txt", "-f", "in.txt"] `shouldBe` Nothing

module WolframSpec (spec) where

import Test.Hspec
import Lib

spec :: Spec
spec = do
  describe "wolfram" $ do
    it "generates the correct output for rule 30, start 0, lines 60" $ do

      expectedOutput <- lines <$> readFile "test/rule30_start0_lines60.txt"

      let args = ["--rule", "30", "--start", "0", "--lines", "60"]
          conf = getOpts defaultConf args

      case conf of
        Just confVal -> do
          let output = wolfram confVal (getFirstLine (Just 30) 0 0 "  *  ")
          output `shouldBe` expectedOutput
        Nothing -> expectationFailure "Failed to parse config"

    it "generates the correct output for rule 30, start 10, lines 20" $ do

      expectedOutput <- lines <$> readFile "test/rule30_start10_lines20.txt"

      let args = ["--rule", "30", "--start", "10", "--lines", "20"]
          conf = getOpts defaultConf args

      case conf of
        Just confVal -> do
          let output = wolfram confVal (getFirstLine (Just 30) 10 0 "  *  ")
          output `shouldBe` expectedOutput
        Nothing -> expectationFailure "Failed to parse config"

    it "generates the correct output for rule 30, start 50, lines 20" $ do

      expectedOutput <- lines <$> readFile "test/rule30_start50_lines20.txt"

      let args = ["--rule", "30", "--start", "50", "--lines", "20"]
          conf = getOpts defaultConf args

      case conf of
        Just confVal -> do
          let output = wolfram confVal (getFirstLine (Just 30) 50 0 "  *  ")
          output `shouldBe` expectedOutput
        Nothing -> expectationFailure "Failed to parse config"

    it "generates the correct output for rule 90, start 10, lines 20" $ do

      expectedOutput <- lines <$> readFile "test/rule90_start10_lines20.txt"

      let args = ["--rule", "90", "--start", "10", "--lines", "20"]
          conf = getOpts defaultConf args

      case conf of
        Just confVal -> do
          let output = wolfram confVal (getFirstLine (Just 90) 10 0 "  *  ")
          output `shouldBe` expectedOutput
        Nothing -> expectationFailure "Failed to parse config"

    it "generates the correct output for rule 110, start 10, lines 20" $ do

      expectedOutput <- lines <$> readFile "test/rule110_start10_lines20.txt"

      let args = ["--rule", "110", "--start", "10", "--lines", "20"]
          conf = getOpts defaultConf args

      case conf of
        Just confVal -> do
          let output = wolfram confVal (getFirstLine (Just 110) 10 0 "  *  ")
          output `shouldBe` expectedOutput
        Nothing -> expectationFailure "Failed to parse config"

    it "generates the correct output for rule 34, lines 6, window 9" $ do

      expectedOutput <- lines <$> readFile "test/rule34_lines6_window9.txt"

      let args = ["--rule", "34", "--lines", "6", "--window", "9"]
          conf = getOpts defaultConf args

      case conf of
        Just confVal -> do
          let output = wolfram confVal (getFirstLine (Just 34) 0 0 "  *  ")
          output `shouldBe` expectedOutput
        Nothing -> expectationFailure "Failed to parse config"

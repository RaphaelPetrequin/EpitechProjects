{-
-- EPITECH PROJECT, 2025
-- pandoc
-- File description:
-- PandocSpec
-}

module PandocSpec (spec) where

import Test.Hspec
import Pandoc(pandoc)
-- import System.IO.Silently (capture_)
-- import Control.Exception (try, SomeException)

import Config

spec :: Spec
spec = do
    describe "Pandoc" $ do
        it "Json header to Json header" $ do
            let options = Options {iFile = "test/examples/header/header.json", oFormat = JSON, oFile = Just "test/result/header.json", iFormat = Just JSON}
            pandoc options
            jsonContent <- readFile "test/result/header.json"
            exceptedContent <- readFile "test/examples/header/header.json"
            jsonContent `shouldBe` exceptedContent
        -- it "Invalid file to parse" $ do
        --     let options = Options {iFile = "test/examples/invalid.html", oFormat = JSON, oFile = Just "test/result/header.json", iFormat = Just JSON}
        --     result <- try (capture_ $ pandoc options) :: IO (Either SomeException String)
        --     case result of
        --         Left _ -> return ()
        --         Right output -> expectationFailure $ "Expected an error, but got: " ++ output

        -- it "No oFile | Json header" $ do
        --     let options = Options {iFile = "test/examples/header/header.json", oFormat = JSON, oFile = Nothing, iFormat = Just JSON}
        --     result <- capture_ $ pandoc options
        --     exceptedContent <- readFile "test/examples/header/header.json"
        --     result `shouldContain` exceptedContent
        -- it "No iFormat | Json header" $ do
        --     let options = Options {iFile = "test/examples/header/header.json", oFormat = JSON, oFile = Nothing, iFormat = Nothing}
        --     result <- try (capture_ $ pandoc options) :: IO (Either SomeException String)
        --     case result of
        --         Left _ -> return ()
        --         Right output -> expectationFailure $ "Expected an error, but got: " ++ output

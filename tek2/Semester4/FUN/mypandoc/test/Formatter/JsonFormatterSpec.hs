{-
-- EPITECH PROJECT, 2025
-- pandoc
-- File description:
-- JsonFormatterSpec
-}


module Formatter.JsonFormatterSpec (spec) where

import Test.Hspec
import Pandoc(pandoc)

import Config

spec :: Spec
spec = do
    describe "Formatter.JsonFormatter.JsonFiles" $ do
        it "Json header to Json header" $ do
            let options = Options {iFile = "test/examples/header/header.json", oFormat = JSON, oFile = Just "test/result/header.json", iFormat = Just JSON}
            pandoc options
            jsonContent <- readFile "test/result/header.json"
            exceptedContent <- readFile "test/examples/header/header.json"
            jsonContent `shouldBe` exceptedContent
        it "Json shortheader to Json shortheader" $ do
            let options = Options {iFile = "test/examples/header/shortheader.json", oFormat = JSON, oFile = Just "test/result/shortheader.json", iFormat = Just JSON}
            pandoc options
            jsonContent <- readFile "test/result/shortheader.json"
            exceptedContent <- readFile "test/examples/header/shortheader.json"
            jsonContent `shouldBe` exceptedContent
        it "Json syntaxe to json syntaxe" $ do
            let options = Options {iFile = "test/examples/syntaxe/syntaxe.json", oFormat = JSON, oFile = Just "test/result/syntaxe.json", iFormat = Just JSON}
            pandoc options
            jsonContent <- readFile "test/result/syntaxe.json"
            exceptedContent <- readFile "test/examples/syntaxe/syntaxe.json"
            jsonContent `shouldBe` exceptedContent
        -- it "Json codeblocks to json codeblocks" $ do
        --     let options = Options {iFile = "test/examples/codeblocks/codeblocks.json", oFormat = JSON, oFile = Just "test/result/codeblocks.json", iFormat = Just JSON}
        --     pandoc options
        --     jsonContent <- readFile "test/result/codeblocks.json"
        --     exceptedContent <- readFile "test/examples/codeblocks/codeblocks.json"
        --     jsonContent `shouldBe` exceptedContent
    
    describe "Formatter.JsonFormatter.XmlFiles" $ do
        it "Xml header to Json header" $ do
            let options = Options {iFile = "test/examples/header/header.xml", oFormat = JSON, oFile = Just "test/result/header.json", iFormat = Just XML}
            pandoc options
            jsonContent <- readFile "test/result/header.json"
            exceptedContent <- readFile "test/examples/header/header.json"
            jsonContent `shouldBe` exceptedContent
        it "Xml shortheader to Json shortheader" $ do
            let options = Options {iFile = "test/examples/header/shortheader.xml", oFormat = JSON, oFile = Just "test/result/shortheader.json", iFormat = Just XML}
            pandoc options
            jsonContent <- readFile "test/result/shortheader.json"
            exceptedContent <- readFile "test/examples/header/shortheader.json"
            jsonContent `shouldBe` exceptedContent
        it "Xml syntaxe to Json syntaxe" $ do
            let options = Options {iFile = "test/examples/syntaxe/syntaxe.xml", oFormat = JSON, oFile = Just "test/result/syntaxe.json", iFormat = Just XML}
            pandoc options
            jsonContent <- readFile "test/result/syntaxe.json"
            exceptedContent <- readFile "test/examples/syntaxe/syntaxe.json"
            jsonContent `shouldBe` exceptedContent

    describe "Formatter.JsonFormatter.MdFiles" $ do
        it "Markdown header to Json header" $ do
            let options = Options {iFile = "test/examples/header/header.md", oFormat = JSON, oFile = Just "test/result/header.json", iFormat = Just Markdown}
            pandoc options
            jsonContent <- readFile "test/result/header.json"
            exceptedContent <- readFile "test/examples/header/header.json"
            jsonContent `shouldBe` exceptedContent
        it "Markdown shortheader to Json shorHeader" $ do
            let options = Options {iFile = "test/examples/header/shortheader.md", oFormat = JSON, oFile = Just "test/result/shortheader.json", iFormat = Just Markdown}
            pandoc options
            jsonContent <- readFile "test/result/shortheader.json"
            exceptedContent <- readFile "test/examples/header/shortheader.json"
            jsonContent `shouldBe` exceptedContent
        it "Markdown syntaxe to Json syntaxe" $ do
            let options = Options {iFile = "test/examples/syntaxe/syntaxe.md", oFormat = JSON, oFile = Just "test/result/syntaxe.json", iFormat = Just Markdown}
            pandoc options
            jsonContent <- readFile "test/result/syntaxe.json"
            exceptedContent <- readFile "test/examples/syntaxe/syntaxe.json"
            jsonContent `shouldBe` exceptedContent
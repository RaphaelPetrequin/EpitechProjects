{-
-- EPITECH PROJECT, 2025
-- pandoc
-- File description:
-- MarkdownFormatterSpec
-}


module Formatter.MarkdownFormatterSpec (spec) where

import Test.Hspec
import Pandoc(pandoc)

import Config

spec :: Spec
spec = do
    describe "Formatter.MarkdownFormatter.JsonFiles" $ do
        it "Json header to Markdown header" $ do
            let options = Options {iFile = "test/examples/header/header.json", oFormat = Markdown, oFile = Just "test/result/header.md", iFormat = Just JSON}
            pandoc options
            mdContent <- readFile "test/result/header.md"
            exceptedContent <- readFile "test/examples/header/header.md"
            mdContent `shouldBe` exceptedContent
        it "Json shortheader to Markdown shortheader" $ do
            let options = Options {iFile = "test/examples/header/shortheader.json", oFormat = Markdown, oFile = Just "test/result/shortheader.md", iFormat = Just JSON}
            pandoc options
            mdContent <- readFile "test/result/shortheader.md"
            exceptedContent <- readFile "test/examples/header/shortheader.md"
            mdContent `shouldBe` exceptedContent
        it "Json syntaxe to Markdown syntaxe" $ do
            let options = Options {iFile = "test/examples/syntaxe/syntaxe.json", oFormat = Markdown, oFile = Just "test/result/syntaxe.md", iFormat = Just JSON}
            pandoc options
            mdContent <- readFile "test/result/syntaxe.md"
            exceptedContent <- readFile "test/examples/syntaxe/syntaxe.md"
            mdContent `shouldBe` exceptedContent
        
    describe "Formatter.MarkdownFormatter.XmlFiles" $ do
        it "Xml header to Markdown header" $ do
            let options = Options {iFile = "test/examples/header/header.xml", oFormat = Markdown, oFile = Just "test/result/header.md", iFormat = Just XML}
            pandoc options
            mdContent <- readFile "test/result/header.md"
            exceptedContent <- readFile "test/examples/header/header.md"
            mdContent `shouldBe` exceptedContent
        it "Xml shortheader to Markdown shortheader" $ do
            let options = Options {iFile = "test/examples/header/shortheader.xml", oFormat = Markdown, oFile = Just "test/result/shortheader.md", iFormat = Just XML}
            pandoc options
            mdContent <- readFile "test/result/shortheader.md"
            exceptedContent <- readFile "test/examples/header/shortheader.md"
            mdContent `shouldBe` exceptedContent
        it "Xml syntaxe to Markdown syntaxe" $ do
            let options = Options {iFile = "test/examples/syntaxe/syntaxe.xml", oFormat = Markdown, oFile = Just "test/result/syntaxe.md", iFormat = Just XML}
            pandoc options
            mdContent <- readFile "test/result/syntaxe.md"
            exceptedContent <- readFile "test/examples/syntaxe/syntaxe.md"
            mdContent `shouldBe` exceptedContent
    
    describe "Formatter.MarkdownFormatter.MdFiles" $ do
        it "Markdown header to Markdown header" $ do
            let options = Options {iFile = "test/examples/header/header.md", oFormat = Markdown, oFile = Just "test/result/header.md", iFormat = Just Markdown}
            pandoc options
            mdContent <- readFile "test/result/header.md"
            exceptedContent <- readFile "test/examples/header/header.md"
            mdContent `shouldBe` exceptedContent
        it "Markdown shortheader to Markdown shortheader" $ do
            let options = Options {iFile = "test/examples/header/shortheader.md", oFormat = Markdown, oFile = Just "test/result/shortheader.md", iFormat = Just Markdown}
            pandoc options
            mdContent <- readFile "test/result/shortheader.md"
            exceptedContent <- readFile "test/examples/header/shortheader.md"
            mdContent `shouldBe` exceptedContent
        it "Markdown syntaxe to Markdown syntaxe" $ do
            let options = Options {iFile = "test/examples/syntaxe/syntaxe.md", oFormat = Markdown, oFile = Just "test/result/syntaxe.md", iFormat = Just Markdown}
            pandoc options
            mdContent <- readFile "test/result/syntaxe.md"
            exceptedContent <- readFile "test/examples/syntaxe/syntaxe.md"
            mdContent `shouldBe` exceptedContent
        it "Markdown codeblocks to Markdown codeblocks" $ do
            let options = Options {iFile = "test/examples/codeblocks/codeblocks.md", oFormat = Markdown, oFile = Just "test/result/codeblocks.md", iFormat = Just Markdown}
            pandoc options
            mdContent <- readFile "test/result/codeblocks.md"
            exceptedContent <- readFile "test/examples/codeblocks/codeblocks.md"
            mdContent `shouldBe` exceptedContent
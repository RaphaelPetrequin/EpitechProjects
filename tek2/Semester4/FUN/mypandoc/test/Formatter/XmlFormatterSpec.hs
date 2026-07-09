{-
-- EPITECH PROJECT, 2025
-- pandoc
-- File description:
-- XmlFormatterSpec
-}


module Formatter.XmlFormatterSpec (spec) where

import Test.Hspec
import Pandoc(pandoc)

import Config

spec :: Spec
spec = do
    describe "Formatter.XmlFormatter.JsonFiles" $ do
        it "Json header to XML header" $ do
            let options = Options {iFile = "test/examples/header/header.json", oFormat = XML, oFile = Just "test/result/header.xml", iFormat = Just JSON}
            pandoc options
            xmlContent <- readFile "test/result/header.xml"
            exceptedContent <- readFile "test/examples/header/header.xml"
            xmlContent `shouldBe` exceptedContent
        it "Json shortheader to XML shortheader" $ do
            let options = Options {iFile = "test/examples/header/shortheader.json", oFormat = XML, oFile = Just "test/result/shortheader.xml", iFormat = Just JSON}
            pandoc options
            xmlContent <- readFile "test/result/shortheader.xml"
            exceptedContent <- readFile "test/examples/header/shortheader.xml"
            xmlContent `shouldBe` exceptedContent
        it "Json syntaxe to XML syntaxe" $ do
            let options = Options {iFile = "test/examples/syntaxe/syntaxe.json", oFormat = XML, oFile = Just "test/result/syntaxe.xml", iFormat = Just JSON}
            pandoc options
            xmlContent <- readFile "test/result/syntaxe.xml"
            exceptedContent <- readFile "test/examples/syntaxe/syntaxe.xml"
            xmlContent `shouldBe` exceptedContent
    
    describe "Formatter.XmlFormatter.XmlFiles" $ do
        it "Xml header to XML header" $ do
            let options = Options {iFile = "test/examples/header/header.xml", oFormat = XML, oFile = Just "test/result/header.xml", iFormat = Just XML}
            pandoc options
            xmlContent <- readFile "test/result/header.xml"
            exceptedContent <- readFile "test/examples/header/header.xml"
            xmlContent `shouldBe` exceptedContent
        it "Xml shortheader to XML shortheader" $ do
            let options = Options {iFile = "test/examples/header/shortheader.xml", oFormat = XML, oFile = Just "test/result/shortheader.xml", iFormat = Just XML}
            pandoc options
            xmlContent <- readFile "test/result/shortheader.xml"
            exceptedContent <- readFile "test/examples/header/shortheader.xml"
            xmlContent `shouldBe` exceptedContent
        it "Xml syntaxe to XML syntaxe" $ do
            let options = Options {iFile = "test/examples/syntaxe/syntaxe.xml", oFormat = XML, oFile = Just "test/result/syntaxe.xml", iFormat = Just XML}
            pandoc options
            xmlContent <- readFile "test/result/syntaxe.xml"
            exceptedContent <- readFile "test/examples/syntaxe/syntaxe.xml"
            xmlContent `shouldBe` exceptedContent
    
    describe "Formatter.XmlFormatter.MdFiles" $ do
        it "Markdown header to Xml header" $ do
            let options = Options {iFile = "test/examples/header/header.md", oFormat = XML, oFile = Just "test/result/header.xml", iFormat = Just Markdown}
            pandoc options
            jsonContent <- readFile "test/result/header.xml"
            exceptedContent <- readFile "test/examples/header/header.xml"
            jsonContent `shouldBe` exceptedContent
        it "Markdown shortheader to Xml shortheader" $ do
            let options = Options {iFile = "test/examples/header/shortheader.md", oFormat = XML, oFile = Just "test/result/shortheader.xml", iFormat = Just Markdown}
            pandoc options
            jsonContent <- readFile "test/result/shortheader.xml"
            exceptedContent <- readFile "test/examples/header/shortheader.xml"
            jsonContent `shouldBe` exceptedContent
        it "Markdown syntaxe to Xml syntaxe" $ do
            let options = Options {iFile = "test/examples/syntaxe/syntaxe.md", oFormat = XML, oFile = Just "test/result/syntaxe.xml", iFormat = Just Markdown}
            pandoc options
            jsonContent <- readFile "test/result/syntaxe.xml"
            exceptedContent <- readFile "test/examples/syntaxe/syntaxe.xml"
            jsonContent `shouldBe` exceptedContent
{-
-- EPITECH PROJECT, 2025
-- pandoc
-- File description:
-- Parser
-}

module Parser.AllParserSpec (spec) where

import Test.Hspec
import Parser.XML
import Parser.Markdown
import Parser.JSON

spec :: Spec
spec = do
    describe "Parser.AllParser" $ do
        it "compare headerParsing" $ do
            xmlContent <- readFile "test/examples/header/header.xml"
            jsonContent <- readFile "test/examples/header/header.json"
            mdContent <- readFile "test/examples/header/header.md"
            let xmlRes = parseXML xmlContent
            let jsonRes = parseJSON jsonContent
            let mdRes = parseMarkdown mdContent
            jsonRes `shouldBe` xmlRes
            xmlRes `shouldBe` mdRes
            mdRes `shouldBe` jsonRes
        it "compare short headerParsing" $ do
            xmlContent <- readFile "test/examples/header/shortheader.xml"
            jsonContent <- readFile "test/examples/header/shortheader.json"
            mdContent <- readFile "test/examples/header/shortheader.md"
            let xmlRes = parseXML xmlContent
            let jsonRes = parseJSON jsonContent
            let mdRes = parseMarkdown mdContent
            jsonRes `shouldBe` xmlRes
            xmlRes `shouldBe` mdRes
            mdRes `shouldBe` jsonRes
        it "compare syntaxe Parsing" $ do
            xmlContent <- readFile "test/examples/syntaxe/syntaxe.xml"
            jsonContent <- readFile "test/examples/syntaxe/syntaxe.json"
            mdContent <- readFile "test/examples/syntaxe/syntaxe.md"
            let xmlRes = parseXML xmlContent
            let jsonRes = parseJSON jsonContent
            let mdRes = parseMarkdown mdContent
            jsonRes `shouldBe` xmlRes
            xmlRes `shouldBe` mdRes
            mdRes `shouldBe` jsonRes
        it "compare invalid header parsing" $ do
            xmlContent <- readFile "test/examples/header/invalidheader.xml"
            jsonContent <- readFile "test/examples/header/invalidheader.json"
            mdContent <- readFile "test/examples/header/invalidheader.md"
            let xmlRes = parseXML xmlContent
            let jsonRes = parseJSON jsonContent
            let mdRes = parseMarkdown mdContent
            jsonRes `shouldBe` Nothing
            xmlRes `shouldBe` Nothing
            mdRes `shouldBe` Nothing
        it "compare empty header parsing" $ do
            xmlContent <- readFile "test/examples/header/emptyheader.xml"
            jsonContent <- readFile "test/examples/header/emptyheader.json"
            mdContent <- readFile "test/examples/header/emptyheader.md"
            let xmlRes = parseXML xmlContent
            let jsonRes = parseJSON jsonContent
            let mdRes = parseMarkdown mdContent
            jsonRes `shouldBe` Nothing
            xmlRes `shouldBe` Nothing
            mdRes `shouldBe` Nothing
        it "compare absent header parsing" $ do
            xmlContent <- readFile "test/examples/header/absentheader.xml"
            jsonContent <- readFile "test/examples/header/absentheader.json"
            mdContent <- readFile "test/examples/header/absentheader.md"
            let xmlRes = parseXML xmlContent
            let jsonRes = parseJSON jsonContent
            let mdRes = parseMarkdown mdContent
            jsonRes `shouldBe` Nothing
            xmlRes `shouldBe` Nothing
            mdRes `shouldBe` Nothing

        -- it "compare codeblocks syntax" $ do
        --     xmlContent <- readFile "test/examples/codeblocks/codeblocks.xml"
        --     jsonContent <- readFile "test/examples/codeblocks/codeblocks.json"
        --     mdContent <- readFile "test/examples/codeblocks/codeblocks.md"
        --     let xmlRes = parseXML xmlContent
        --     let jsonRes = parseJSON jsonContent
        --     let  mdRes = parseMarkdown mdContent
        --     -- jsonRes `shouldBe` xmlRes
        --     -- xmlRes `shouldBe` mdRes
        --     mdRes `shouldBe` jsonRes
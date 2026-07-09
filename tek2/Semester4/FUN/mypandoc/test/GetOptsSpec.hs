{-
-- EPITECH PROJECT, 2025
-- compressor
-- File description:
-- GetOptsSpec
-}

module GetOptsSpec (spec) where

import Test.Hspec
import GetOpts
import Config

spec :: Spec
spec = do
  describe "getOpts" $ do

    it "parses valid opts arguments" $ do
      getOpts ["-i", "test/examples/syntaxe/syntaxe.xml", "-f", "markdown", "-o", "outputFile.txt", "-e", "xml"]
        `shouldReturn` Just Options {iFile = "test/examples/syntaxe/syntaxe.xml", oFormat = Markdown, oFile = Just "outputFile.txt", iFormat = Just XML}

      getOpts ["-i", "test/examples/syntaxe/syntaxe.json", "-o", "outputFile.txt", "-f", "markdown", "-e", "json"]
        `shouldReturn` Just Options {iFile = "test/examples/syntaxe/syntaxe.json", oFormat = Markdown, oFile = Just "outputFile.txt", iFormat = Just JSON}

      getOpts ["-i", "test/examples/syntaxe/syntaxe.md", "-f", "markdown", "-o", "outputFile.txt"]
        `shouldReturn` Just Options {iFile = "test/examples/syntaxe/syntaxe.md", oFormat = Markdown, oFile = Just "outputFile.txt", iFormat = Just Markdown}

      getOpts ["-i", "test/examples/syntaxe/syntaxe.xml", "-f", "markdown", "-e", "xml"]
        `shouldReturn` Just Options {iFile = "test/examples/syntaxe/syntaxe.xml", oFormat = Markdown, oFile = Nothing, iFormat = Just XML}

      getOpts ["-i", "test/examples/syntaxeMD.xml", "-f", "markdown", "-e", "markdown"]
        `shouldReturn` Just Options {iFile = "test/examples/syntaxeMD.xml", oFormat = Markdown, oFile = Nothing, iFormat = Just Markdown}

      getOpts ["-i", "test/examples/syntaxe/syntaxe.xml", "-f", "markdown"]
        `shouldReturn` Just Options {iFile = "test/examples/syntaxe/syntaxe.xml", oFormat = Markdown, oFile = Nothing, iFormat = Just XML}

    it "parse no input / output filename" $ do
      getOpts ["-i", "-f", "markdown", "-o", "outputFile.txt", "-e", "xml"]
        `shouldReturn` Nothing

      getOpts ["-f", "markdown", "-o", "outputFile.txt", "-e", "xml"]
        `shouldReturn` Nothing

      getOpts ["-i", "test/examples/syntaxe/syntaxe.xml", "-o", "-e", "xml"]
        `shouldReturn` Nothing

      getOpts ["-i", "test/examples/syntaxe/syntaxe.xml", "-f", "markdown", "-o"]
        `shouldReturn` Nothing

    it "parse no format / invalid format" $ do
      getOpts ["-i", "test/examples/syntaxe/syntaxeMD.xml", "-f", "markdown", "-e"]
        `shouldReturn` Nothing

    it "parse no format / invalid format" $ do
      getOpts ["-i", "test/examples/syntaxe/syntaxeMD.xml", "-f", "markdown", "-e", "xml"]
        `shouldReturn` Nothing

      getOpts ["-i", "test/examples/syntaxe/syntaxe.md", "-f", "markdown", "-e", "xml"]
        `shouldReturn` Nothing

      getOpts ["-i", "test/examples/syntaxe/syntaxe.xml", "-f", "markdown", "-e", "heheheh"]
        `shouldReturn` Nothing

      getOpts ["-i", "test/examples/syntaxe/syntaxe.xml", "-f", "-e", "xml"]
        `shouldReturn` Nothing

      getOpts ["-i", "test/examples/syntaxe/syntaxe.xml", "-e", "xml"]
        `shouldReturn` Nothing

      getOpts ["-i", "test/examples/syntaxe/syntaxe.xml", "-f", "gahheh", "-e", "xml"]
        `shouldReturn` Nothing

    it "parse invalid arguments" $ do
      getOpts ["-i", "test/examples/syntaxe/syntaxe.xml", "-f", "markdown", "-e", "json"]
        `shouldReturn` Nothing

      getOpts ["-i", "test/examples/syntaxe/syntaxe.xml", "-f", "markdown", "-o", "outputFile.txt", "-e"]
        `shouldReturn` Nothing

      getOpts ["-i", "test/examples/syntaxe/syntaxe.xml", "-f", "markdown", "-o", "outputFile.txt", "-e", "json", "-c"]
        `shouldReturn` Nothing

      getOpts ["-i", "test/examples/syntaxe/syntaxe.xml", "-f", "markdown", "-o", "outputFile.txt", "-e", "json"]
        `shouldReturn` Nothing

    it "parse empty file" $ do
      getOpts ["-i", "test/examples/empty.json", "-f", "markdown", "-o", "outputFile.txt", "-e", "xml"]
        `shouldReturn`Nothing

{-
-- EPITECH PROJECT, 2025
-- pandoc
-- File description:
-- BaseSpec
-}

module Parser.BaseSpec (spec) where

import Test.Hspec
import Parser.Base(Parser(..)
  , parseChar
  , parseAnyChar
  , parseDigit
  , parseString
  , parseMany
  , parseSome
  , parseOr
  , parseAnd
  , parseAndWith
  , parseUInt
  , parseInt
  , parseTuple
  , parseSpaces
  , lexeme
  , symbol
  , satisfy
  , char
  , string
  , many
  , some
  , parseNewLine
  , manyTill)

spec :: Spec
spec = do
    describe "Parser.BaseSpec" $ do
        it "parseChar" $ do
            let testParser = parseChar 'a'
            runParser (testParser) "abc" `shouldBe` Just ('a', "bc")
            runParser (testParser) "xyz" `shouldBe` Nothing
            runParser (testParser) "" `shouldBe` Nothing
        it "parseAnyChar" $ do
            let testParser = parseAnyChar "ja"
            runParser (testParser) "abc" `shouldBe` Just ('a', "bc")
            runParser (testParser) "" `shouldBe` Nothing
            runParser (testParser) "xyz" `shouldBe` Nothing
        it "parseDigit" $ do
            let testParser = parseDigit
            runParser (testParser) "123abc" `shouldBe` Just ('1', "23abc")
            runParser (testParser) "abc" `shouldBe` Nothing
            runParser (testParser) "" `shouldBe` Nothing
        it "parseString" $ do
            let testParser = parseString "hello"
            runParser (testParser) "hello world" `shouldBe` Just ("hello", " world")
            runParser (testParser) "world" `shouldBe` Nothing
            runParser (testParser) "" `shouldBe` Nothing
        it "parseMany" $ do
            let testParser = parseMany (parseChar 'a')
            runParser (testParser) "aaab" `shouldBe` Just ("aaa", "b")
            runParser (testParser) "b" `shouldBe` Just ("", "b")
            runParser (testParser) "" `shouldBe` Just ("", "")
        it "parseSome" $ do
            let testParser = parseSome (parseChar 'a')
            runParser (testParser) "aaab" `shouldBe` Just ("aaa", "b")
            runParser (testParser) "b" `shouldBe` Nothing
            runParser (testParser) "" `shouldBe` Nothing
        it "parseOr" $ do
            let testParser = parseOr (parseChar 'a') (parseChar 'b')
            runParser (testParser) "abc" `shouldBe` Just ('a', "bc")
            runParser (testParser) "bcd" `shouldBe` Just ('b', "cd")
            runParser (testParser) "" `shouldBe` Nothing
        it "parseAnd" $ do
            let testParser = parseAnd (parseChar 'a') (parseChar 'b')
            runParser (testParser) "abc" `shouldBe` Just (('a', 'b'), "c")
            runParser (testParser) "bcd" `shouldBe` Nothing
            runParser (testParser) "" `shouldBe` Nothing
        it "parseAndWith" $ do
            let testParser = parseAndWith (,) (parseChar 'a') (parseChar 'b')
            runParser testParser "abcd" `shouldBe` Just (('a', 'b'), "cd")
            runParser testParser "bcd" `shouldBe` Nothing
            runParser testParser "" `shouldBe` Nothing
        it "parseUInt" $ do
            let testParser = parseUInt
            runParser testParser "123abc" `shouldBe` Just (123, "abc")
            runParser testParser "abc" `shouldBe` Nothing
            runParser testParser "" `shouldBe` Nothing
        it "parseInt" $ do
            let testParser = parseInt
            runParser testParser "123abc" `shouldBe` Just (123, "abc")
            runParser testParser "-123abc" `shouldBe` Just (-123, "abc")
            runParser testParser "abc" `shouldBe` Nothing
            runParser testParser "" `shouldBe` Nothing
        it "parseTuple" $ do
            let testParser = parseTuple (parseChar 'a')
            runParser testParser "(a,a)" `shouldBe` Just (('a', 'a'), "")
            runParser testParser "(a,b)" `shouldBe` Nothing
            runParser testParser "(b,c)" `shouldBe` Nothing
            runParser testParser "" `shouldBe` Nothing
        it "parseSpaces" $ do
            let testParser = parseSpaces
            runParser testParser "   abc" `shouldBe` Just ((), "abc")
            runParser testParser "abc" `shouldBe` Just ((), "abc")
            runParser testParser "" `shouldBe` Just ((), "")
        it "lexeme" $ do
            let testParser = lexeme (parseChar 'a')
            runParser testParser "   a" `shouldBe` Nothing
            runParser testParser "a    c" `shouldBe` Just ('a', "c")
            runParser testParser "abc" `shouldBe` Just ('a', "bc")
            runParser testParser "" `shouldBe` Nothing
        it "symbol" $ do
            let testParser = symbol '$'
            runParser testParser "$     world" `shouldBe` Just ('$', "world")
            runParser testParser "$world" `shouldBe` Just ('$', "world")
            runParser testParser "hello" `shouldBe` Nothing
            runParser testParser "" `shouldBe` Nothing
        it "satisfy" $ do
            let testParser = satisfy (\c -> c == 'a')
            runParser testParser "abc" `shouldBe` Just ('a', "bc")
            runParser testParser "xyz" `shouldBe` Nothing
            runParser testParser "" `shouldBe` Nothing
        it "char" $ do
            let testParser = char 'a'
            runParser testParser "abc" `shouldBe` Just ('a', "bc")
            runParser testParser "xyz" `shouldBe` Nothing
            runParser testParser "" `shouldBe` Nothing
        it "string" $ do
            let testParser = string "hello"
            runParser testParser "hello world" `shouldBe` Just ("hello", " world")
            runParser testParser "world" `shouldBe` Nothing
            runParser testParser "" `shouldBe` Nothing
        it "many" $ do
            let testParser = many (parseChar 'a')
            runParser testParser "aaab" `shouldBe` Just ("aaa", "b")
            runParser testParser "b" `shouldBe` Just ("", "b")
            runParser testParser "" `shouldBe` Just ("", "")
        it "some" $ do
            let testParser = some (parseChar 'a')
            runParser testParser "aaab" `shouldBe` Just ("aaa", "b")
            runParser testParser "b" `shouldBe` Nothing
            runParser testParser "" `shouldBe` Nothing
        it "manyTill" $ do
            let testParser = manyTill (parseChar 'a') (parseChar 'b')
            runParser testParser "aaabbaa" `shouldBe` Just ("aaa", "baa")
            runParser testParser "baaa" `shouldBe` Just ("", "aaa")
            runParser testParser "" `shouldBe` Nothing
        it "parseNewLine" $ do
            let testParser = parseNewLine
            runParser testParser "\n" `shouldBe` Just ((), "")
            runParser testParser "abc" `shouldBe` Nothing
            runParser testParser "\n    " `shouldBe` Just ((), "")

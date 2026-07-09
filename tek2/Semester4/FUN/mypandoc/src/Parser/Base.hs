{-
-- EPITECH PROJECT, 2025
-- pandoc
-- File description:
-- BaseParser
-}

module Parser.Base
  ( Parser(..)  -- <- Exporting mkParser (constructor for Parser)
  , parseChar
  , parseAnyChar
  , parseDigit
  , parseString
  , parseMany
  , parseNewLine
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
  , manyTill
  , (<|>)
  , empty
  ) where

import Control.Applicative
import Control.Monad ((>=>))
import Data.Bifunctor (first)

newtype Parser a = Parser { runParser :: String -> Maybe (a, String) }

instance Functor Parser where
  fmap f (Parser p) = Parser (fmap (first f) . p)

instance Applicative Parser where
  pure x = Parser (\s -> Just (x, s))
  Parser pf <*> Parser px = Parser (pf >=> \(f, s) -> px s >>= \(x, s') -> Just (f x, s'))

instance Alternative Parser where
  empty = Parser (const Nothing)
  Parser p1 <|> Parser p2 = Parser (\s -> p1 s <|> p2 s)

instance Monad Parser where
  Parser p >>= f = Parser (p >=> \(x, s) -> runParser (f x) s)

instance MonadFail Parser where
  fail _ = empty

parseChar :: Char -> Parser Char
parseChar c = Parser $ \input -> case input of
  (x:xs) | x == c -> Just (x, xs)
  _               -> Nothing

parseAnyChar :: String -> Parser Char
parseAnyChar chars = Parser $ \input -> case input of
  (x:xs) | x `elem` chars -> Just (x, xs)
  _                       -> Nothing

parseDigit :: Parser Char
parseDigit = parseAnyChar ['0'..'9']

parseString :: String -> Parser String
parseString = traverse parseChar

parseMany :: Parser a -> Parser [a]
parseMany = many

parseSome :: Parser a -> Parser [a]
parseSome = some

parseOr :: Parser a -> Parser a -> Parser a
parseOr = (<|>)

parseAnd :: Parser a -> Parser b -> Parser (a, b)
parseAnd = liftA2 (,)

parseAndWith :: (a -> b -> c) -> Parser a -> Parser b -> Parser c
parseAndWith = liftA2

parseUInt :: Parser Int
parseUInt = fmap read (some parseDigit)

parseInt :: Parser Int
parseInt = (negate <$> (parseChar '-' *> parseUInt)) <|> parseUInt

parseTuple :: Parser a -> Parser (a, a)
parseTuple p = do
  _ <- parseChar '('
  a1 <- p
  _ <- parseChar ','
  a2 <- p
  _ <- parseChar ')'
  return (a1, a2)

-- Skip whitespace
parseSpaces :: Parser ()
parseSpaces = () <$ parseMany (parseAnyChar " \t\n\r")

-- Skip a \n and all the spaces after
parseNewLine :: Parser ()
parseNewLine = () <$ (parseChar '\n' *> parseSpaces)

-- Wraps any parser p, and after it succeeds, it automatically skips trailing spaces
lexeme :: Parser a -> Parser a
lexeme p = p <* parseSpaces

-- Function to parse a specific character, and skip any spaces after it
symbol :: Char -> Parser Char
symbol = lexeme . parseChar

satisfy :: (Char -> Bool) -> Parser Char
satisfy _pred = Parser $ \input -> case input of
  (c:cs) | _pred c -> Just (c, cs)
  _               -> Nothing

char :: Char -> Parser Char
char c = satisfy (== c)

string :: String -> Parser String
string = traverse char

manyTill :: Parser a -> Parser end -> Parser [a]
manyTill p end = go
  where
    go = (end *> pure []) <|> ((:) <$> p <*> go)

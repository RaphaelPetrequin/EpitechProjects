{-
-- EPITECH PROJECT, 2025
-- pandoc
-- File description:
-- MarkdownParser
-}

module Parser.Markdown
  ( parseMarkdown
  ) where

import Config
import Data.Maybe (mapMaybe)
import Data.List (intercalate)

-- Main function
parseMarkdown :: String -> Maybe Document
parseMarkdown input = do
  (header, contentLines) <- extractHeader (lines input)
  let (contents, _) = parseLines 0 contentLines
  return $ Document header contents


-- Extract header metadata and return the rest of the content
extractHeader :: [String] -> Maybe (Header, [String])
extractHeader ("---":xs) =
  let (metaLines, rest) = span (/= "---") xs
  in case parseMetadata metaLines of
       Just meta -> Just (meta, drop 1 rest)
       Nothing -> Nothing
extractHeader _ = Nothing

-- Parse metadata lines into a Header
parseMetadata :: [String] -> Maybe Header
parseMetadata lines' =
  let kvs = mapMaybe parseKV lines'
      lookupKey key = lookup key kvs
      maybeTitle = lookupKey "title"
  in case maybeTitle of
       Just t -> Just (Header t (lookupKey "author") (lookupKey "date"))
       Nothing -> Nothing


parseKV :: String -> Maybe (String, String)
parseKV line =
  case break (== ':') line of
    (key, ':':' ':val) -> Just (trim key, trim val)
    _ -> Nothing

-- Remove leading/trailing whitespace
trim :: String -> String
trim = f . f
  where f = reverse . dropWhile (== ' ')

-- Parse lines of Markdown into Content blocks
parseLines :: Int -> [String] -> ([Content], [String])
parseLines _ [] = ([], [])
parseLines currentLevel lines'@(line:rest)
  | Just (level, headTitle) <- isHeader line = 
      parseHeaderLine currentLevel level headTitle rest
  | isCodeStart line  = parseCodeBlock currentLevel rest
  | isListItem line   = parseList currentLevel lines'
  | null line         = parseLines currentLevel rest
  | otherwise         = parseParagraph currentLevel lines'

-- Handle a header line
parseHeaderLine :: Int -> Int -> String -> [String] -> ([Content], [String])
parseHeaderLine currentLevel level headTitle rest
  | level <= currentLevel = ([], headTitle:rest) 
  | otherwise =
      let (innerContent, rest') = parseLines level rest
          section = Section (headTitle, innerContent)
          nestedSection = nestSections (level - currentLevel - 1) section
          (moreContent, finalRest) = parseLines currentLevel rest'
      in (nestedSection : moreContent, finalRest)

-- Handle a code block
parseCodeBlock :: Int -> [String] -> ([Content], [String])
parseCodeBlock currentLevel lines' =
  let (line, rest') = span (/= "```") lines'
      codeBlock = CodeBlock $ Paragraph $ [TextElement (intercalate "\n" line)]
      (moreContent, finalRest) = parseLines currentLevel (drop 1 rest')
  in (codeBlock : moreContent, finalRest)

parseList :: Int -> [String] -> ([Content], [String])
parseList currentLevel lines' =
  let (listLines, rest) = span isListItem lines'
      items = map parseListItem listLines
      listBlock = List items
      (moreContent, finalRest) = parseLines currentLevel rest
  in (listBlock : moreContent, finalRest)

parseListItem :: String -> Item
parseListItem line =
  let contentStr = drop 2 line
  in Item (parseInlines contentStr)

-- Handle a paragraph
parseParagraph :: Int -> [String] -> ([Content], [String])
parseParagraph currentLevel (line:rest) =
  let paragraph = Paragraph (parseInlines line)
      (moreContent, finalRest) = parseLines currentLevel rest
  in (paragraph : moreContent, finalRest)
parseParagraph _ [] = ([], [])

-- Create n nested empty sections wrapping the given section
nestSections :: Int -> Content -> Content
nestSections 0 section = section
nestSections n section = Section ("", [nestSections (n - 1) section])

-- Helpers to detect headers and code blocks
isHeader :: String -> Maybe (Int, String)
isHeader line = case span (== '#') line of
  ([], _) -> Nothing
  (hashes, ' ' : headTitle) -> Just (length hashes, headTitle)
  _ -> Nothing

isCodeStart :: String -> Bool
isCodeStart = (== "```")

isListItem :: String -> Bool
isListItem line = take 2 line == "- "

-- Simple inline parsing
parseInlines :: String -> [Content]
parseInlines "" = []
parseInlines s
  | isImage s     = parseImage s
  | isLink s      = parseLink s
  | isBold s      = parseBold s
  | isItalic s    = parseItalic s
  | isCode s      = parseCodeInline s
  | otherwise     = parseText s

-- Detection helpers
isImage :: String -> Bool
isImage = isPrefixOf "!["

isLink :: String -> Bool
isLink = isPrefixOf "["

isBold :: String -> Bool
isBold = isPrefixOf "**"

isItalic :: String -> Bool
isItalic = isPrefixOf "*"

isCode :: String -> Bool
isCode = isPrefixOf "`"

-- Actual parsing
parseBold :: String -> [Content]
parseBold s =
  let (txt, rest) = breakOn "**" (drop 2 s)
  in Bold txt : parseInlines (drop 2 rest)

parseItalic :: String -> [Content]
parseItalic s =
  let (txt, rest) = breakOn "*" (drop 1 s)
  in Italic txt : parseInlines (drop 1 rest)

parseCodeInline :: String -> [Content]
parseCodeInline s =
  let (txt, rest) = breakOn "`" (drop 1 s)
  in Code txt : parseInlines (drop 1 rest)

parseText :: String -> [Content]
parseText s =
  let (txt, rest) = span (\x -> x `notElem` startDelimiters) s
  in TextElement txt : parseInlines rest

startDelimiters :: [Char]
startDelimiters = "*`[!\n"

parseLink :: String -> [Content]
parseLink s =
  let (text, rest1) = breakOn "]" (drop 1 s)
      rest2 = drop 1 rest1
      url = takeWhile (/= ')') (drop 1 rest2)
      remaining = drop (length url + 2) rest2
  in [Link (url, Paragraph ([TextElement text]))] ++ parseInlines remaining

parseImage :: String -> [Content]
parseImage s =
  let (alt, rest1) = breakOn "]" (drop 2 s)
      rest2 = drop 1 rest1
      url = takeWhile (/= ')') (drop 1 rest2)
      remaining = drop (length url + 2) rest2
  in [Image (url, Paragraph ([TextElement alt]))] ++ parseInlines remaining

-- Utility to check prefix
isPrefixOf :: String -> String -> Bool
isPrefixOf prefix str = prefix == take (length prefix) str

-- Utility to break on delimiter
breakOn :: String -> String -> (String, String)
breakOn delim = go ""
  where
    go acc [] = (acc, "")
    go acc xs@(x:rest)
      | delim `isPrefixOf` xs = (acc, xs)
      | otherwise = go (acc ++ [x]) rest

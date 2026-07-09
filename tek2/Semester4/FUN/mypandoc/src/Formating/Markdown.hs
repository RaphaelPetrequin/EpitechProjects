{-
-- EPITECH PROJECT, 2025
-- pandoc
-- File description:
-- Markdown
-}

module Formating.Markdown
  ( formatingMarkdown
  ) where

import Config

-- Take a document and return a formated string in Markdown format
formatingMarkdown :: Document -> String
formatingMarkdown (Document header contents) = 
  printMarkdownHeader (header) ++ "\n" ++
  printMarkdownContents (contents) 1 False

printMarkdownHeader :: Header -> String
printMarkdownHeader (Header tit auth da) =
  "---\n" ++
  "title: " ++ tit ++ "\n" ++
  maybe "" (\a -> "author: " ++ a ++ "\n") auth ++
  maybe "" (\d -> "date: " ++ d ++ "\n") da ++
  "---\n"

printMarkdownContents :: [Content] -> Int -> Bool -> String
printMarkdownContents [] _ _ = ""
printMarkdownContents [Paragraph subContent] tabNb False =
  printMarkdownContents subContent tabNb False ++ "\n"
printMarkdownContents (Paragraph subContent:xs) tabNb False =
  printMarkdownContents subContent tabNb False ++
  "\n\n" ++ printMarkdownContents xs tabNb False
printMarkdownContents (Paragraph subContent:xs) tabNb True =
  printMarkdownContents subContent tabNb False ++
  printMarkdownContents xs tabNb False
printMarkdownContents (Section ("", subContent):xs) tabNb _ =
  printMarkdownContents subContent (tabNb + 1) False ++
  printMarkdownContents xs tabNb False
printMarkdownContents (Section (secTitle, subContent):xs) tabNb _ =
  getHeaderAmount tabNb ++ " " ++ secTitle ++ "\n\n" ++
  printMarkdownContents subContent (tabNb + 1) False ++
  printMarkdownContents xs tabNb False
printMarkdownContents (Italic x:xs) tabNb _ =
  printMarkdownTextElement "*" x "*" ++
  printMarkdownContents xs tabNb False
printMarkdownContents (Code x:xs) tabNb _ =
  printMarkdownTextElement "`" x "`" ++
  printMarkdownContents xs tabNb False
printMarkdownContents (Bold x:xs) tabNb _ =
  printMarkdownTextElement "**" x "**" ++
  printMarkdownContents xs tabNb False
printMarkdownContents (TextElement x:xs) tabNb _ =
  x ++
  printMarkdownContents xs tabNb False
printMarkdownContents (Link (url, content):xs) tabNb _ =
  printMarkdownDelimElement "[" content "]" tabNb True ++
  printMarkdownTextElement "(" url ")" ++
  printMarkdownContents xs tabNb False
printMarkdownContents (Image (url, content):xs) tabNb _ =
  printMarkdownDelimElement "![" content "]" tabNb True ++
  printMarkdownTextElement "(" url ")" ++
  printMarkdownContents xs tabNb False
printMarkdownContents (CodeBlock x:xs) tabNb _=
  printMarkdownDelimElement "```\n" x "```\n" tabNb False ++
  printMarkdownContents xs tabNb False
printMarkdownContents (List l:xs) tabNb _=
  printMarkdownList l tabNb ++
  printMarkdownContents xs tabNb False

printMarkdownList :: [Item] -> Int -> String
printMarkdownList [] _ = "\n"
printMarkdownList (Item subContent:xs) tabNb =
  "- " ++
  printMarkdownContents subContent (tabNb + 1) True ++ "\n" ++
  printMarkdownList xs tabNb

printMarkdownTextElement :: String -> String -> String -> String
printMarkdownTextElement delim content delim2 =
  delim ++ content ++ delim2

printMarkdownDelimElement :: String -> Content -> String -> Int -> Bool -> String
printMarkdownDelimElement delim content delim2 tabNb ign =
  delim ++
  printMarkdownContents [content] tabNb ign ++
  delim2

getHeaderAmount :: Int -> String
getHeaderAmount n = replicate n '#'

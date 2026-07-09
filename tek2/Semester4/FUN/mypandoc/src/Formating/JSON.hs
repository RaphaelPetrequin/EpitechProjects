{-
-- EPITECH PROJECT, 2025
-- pandoc
-- File description:
-- JSON
-}

module Formating.JSON
  ( formatingJSON
  ) where

import Config

-- Take a document and return a formated string in JSON format
formatingJSON :: Document -> String
formatingJSON (Document header contents) =
  "{\n" ++
  "    \"header\": " ++ printJsonHeader header ++ ",\n" ++
  "    \"body\": [\n" ++ printJsonContents contents 2 False ++
  "    ]\n" ++
  "}"

printJsonHeader :: Header -> String
printJsonHeader (Header tit auth da) =
  "{\n" ++
  "        \"title\": \"" ++ tit ++ "\"" ++
  printJsonMaybeHeader auth da ++
  "    }"

printJsonMaybeHeader :: Maybe String -> Maybe String -> String
printJsonMaybeHeader Nothing Nothing = "\n"
printJsonMaybeHeader (Just auth) Nothing = ",\n" ++
  "        \"author\": " ++ "\"" ++ auth ++ "\"" ++ "\n"
printJsonMaybeHeader Nothing (Just da) = ",\n" ++
  "        \"date\": " ++ "\"" ++ da ++ "\"" ++ "\n"
printJsonMaybeHeader (Just auth) (Just da) = ",\n" ++
  "        \"author\": " ++ "\"" ++ auth ++ "\"" ++ ",\n" ++ 
  "        \"date\": " ++ "\"" ++ da ++ "\"" ++ "\n"

printJsonContents :: [Content] -> Int -> Bool -> String
printJsonContents [] _ _ = ""
printJsonContents (Section (secTitle, contents):xs) tabNb ignTab = 
  printSectionContents (secTitle, contents) xs tabNb ignTab
printJsonContents (Paragraph (subContent):xs) tabNb ignTab =
  getIndentation tabNb ignTab ++ "[\n" ++
  printJsonContents subContent (tabNb + 1) False ++
  getIndentation tabNb False ++ "]" ++
  getComma xs ++
  printJsonContents xs tabNb False
printJsonContents (Italic x:xs) tabNb ignTab =
  printFormatedText "italic" x xs tabNb ignTab
printJsonContents (Bold x:xs) tabNb ignTab =
  printFormatedText "bold" x xs tabNb ignTab
printJsonContents (Code x:xs) tabNb ignTab =
  printFormatedText "code" x xs tabNb ignTab
printJsonContents (TextElement x:xs) tabNb ignTab =
  getIndentation tabNb ignTab ++ "\"" ++ x ++ "\"" ++
  getComma xs ++
  printJsonContents xs tabNb False
printJsonContents (Link (url, content):xs) tabNb ignTab =
  printLinkContents (url, content) xs tabNb ignTab
printJsonContents (Image (url, content):xs) tabNb ignTab =
  printImageContents (url, content) xs tabNb ignTab
printJsonContents (CodeBlock content:xs) tabNb ignTab =
  printCodeBlockContents content xs tabNb ignTab
printJsonContents (List items:xs) tabNb ignTab =
  printListContents items xs tabNb ignTab

printFormatedText :: String -> String -> [Content] -> Int -> Bool -> String
printFormatedText tag content xs tabNb ignTab =
  getIndentation tabNb ignTab ++ "{\n" ++
  getIndentation (tabNb + 1) False ++ "\"" ++ tag ++ "\": \"" ++
  content ++ "\"\n" ++
  getIndentation tabNb False ++ "}" ++ 
  getComma xs ++
  printJsonContents xs tabNb False

printSectionContents :: (String, [Content]) -> [Content] -> Int -> Bool -> String
printSectionContents (secTitle, contents) xs tabNb ignTab =
  openSection tabNb ignTab ++
  sectionBody secTitle contents (tabNb + 2) ++
  closeSection xs tabNb

openSection :: Int -> Bool -> String
openSection tabNb ignTab =
  getIndentation tabNb ignTab ++ "{\n" ++
  getIndentation (tabNb + 1) False ++ "\"section\": {\n"

sectionBody :: String -> [Content] -> Int -> String
sectionBody secTitle contents tabNb =
  getIndentation tabNb False ++ "\"title\": \"" ++ secTitle ++ "\",\n" ++
  getIndentation tabNb False ++ "\"content\": [\n" ++
  printJsonContents contents (tabNb + 1) False ++
  getIndentation tabNb False ++ "]\n" ++
  getIndentation (tabNb - 1) False ++ "}\n"

closeSection :: [Content] -> Int -> String
closeSection xs tabNb =
  getIndentation tabNb False ++ "}" ++
  getComma xs ++
  printJsonContents xs tabNb False

printLinkContents :: (String, Content) -> [Content] -> Int -> Bool -> String
printLinkContents (url, content) xs tabNb ignTab =
  getIndentation tabNb ignTab ++ "{\n" ++
  getIndentation (tabNb + 1) False ++ "\"link\": {\n" ++
  getIndentation (tabNb + 2) False ++ "\"url\": \"" ++ url ++ "\",\n" ++
  getIndentation (tabNb + 2) False ++ "\"content\": " ++ 
  printJsonContents [content] (tabNb + 2) True ++
  getIndentation (tabNb + 1) False ++ "}\n" ++ 
  getIndentation tabNb False ++ "}" ++
  getComma xs ++
  printJsonContents xs tabNb False

printImageContents :: (String, Content) -> [Content] -> Int -> Bool -> String
printImageContents (url, content) xs tabNb ignTab =
  getIndentation tabNb ignTab ++ "{\n" ++
  getIndentation (tabNb + 1) False ++ "\"image\": {\n" ++
  getIndentation (tabNb + 2) False ++ "\"url\": \"" ++ url ++ "\",\n" ++
  getIndentation (tabNb + 2) False ++ "\"alt\": " ++ 
  printJsonContents [content] (tabNb + 2) True ++
  getIndentation (tabNb + 1) False ++ "}\n" ++ 
  getIndentation tabNb False ++ "}" ++
  getComma xs ++
  printJsonContents xs tabNb False

printListContents:: [Item] -> [Content] -> Int -> Bool -> String
printListContents items xs tabNb ignTab =
  getIndentation tabNb ignTab ++ "{\n" ++
  getIndentation (tabNb + 1) False ++ "\"list\": [\n" ++
  printJsonListItems items (tabNb + 2) ++
  getIndentation (tabNb + 1) False ++ "]\n" ++ 
  getIndentation tabNb False ++ "}" ++
  getComma xs ++
  printJsonContents xs tabNb False

printCodeBlockContents :: Content -> [Content] -> Int -> Bool -> String
printCodeBlockContents content xs tabNb ignTab =
  getIndentation tabNb ignTab ++ "{\n" ++
  getIndentation (tabNb + 1) False ++ "\"codeblock\": " ++
  printJsonContents [content] (tabNb + 1) True ++
  getIndentation tabNb False ++ "}" ++
  getComma xs ++
  printJsonContents xs tabNb False

printJsonListItems :: [Item] -> Int -> String
printJsonListItems [] _ = ""
printJsonListItems (Item contents:xs) tabNb =
  getIndentation tabNb False ++ "[\n" ++
  printJsonContents contents (tabNb + 1) False ++
  getIndentation tabNb False ++ "]" ++
  getComma xs ++
  printJsonListItems xs tabNb

getIndentation :: Int -> Bool -> String
getIndentation 0 _ = ""
getIndentation _ True = ""
getIndentation tabNb _ = "    " ++ getIndentation (tabNb - 1) False

getComma ::  [a] -> String
getComma [] = "\n"
getComma _ = ",\n"

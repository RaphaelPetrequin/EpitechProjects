{-
-- EPITECH PROJECT, 2025
-- pandoc
-- File description:
-- XML
-}

module Formating.XML
  ( formatingXML
  ) where

import Config

-- Take a document and return a formated string in XML format
formatingXML :: Document -> String
formatingXML (Document header contents) =
  "<document>\n" ++
  printXmlHeader header ++ 
  "    <body>\n" ++
  printXmlContents contents 2 ++
  "    </body>\n" ++
  "</document>"

printXmlHeader :: Header -> String
printXmlHeader (Header tit auth da) =
  "    <header title=\"" ++ tit ++ "\">" ++
  printXmlMaybeHeader auth da ++
  "</header>\n"

printXmlMaybeHeader :: Maybe String -> Maybe String -> String
printXmlMaybeHeader Nothing Nothing = ""
printXmlMaybeHeader (Just auth) Nothing = "\n" ++
  getIndentation 2 ++ printXmlTags "author" auth ++ "\n" ++
  getIndentation 1
printXmlMaybeHeader Nothing (Just da) = "\n" ++
  getIndentation 2 ++ printXmlTags "date" da ++ "\n" ++ 
  getIndentation 1
printXmlMaybeHeader (Just auth) (Just da) = "\n" ++
  getIndentation 2 ++ printXmlTags "author" auth ++ "\n" ++ 
  getIndentation 2 ++ printXmlTags "date" da ++ "\n" ++ 
  getIndentation 1

printXmlTags :: String -> String -> String
printXmlTags tagName content =
  "<" ++ tagName ++ ">" ++ content ++ "</" ++ tagName ++ ">"

printXmlContents :: [Content] -> Int -> String
printXmlContents [] _ = ""
printXmlContents (Section (secTitle, contents):xs) tabNb = 
  printSectionContents (secTitle, contents) xs tabNb
printXmlContents (Paragraph (subContent):xs) tabNb =
  getIndentation tabNb ++ "<paragraph>" ++
  printXmlContents subContent (tabNb + 1) ++
  "</paragraph>\n" ++
  printXmlContents xs tabNb
printXmlContents (Italic x:xs) tabNb =
  printXmlTags "italic" x ++
  printXmlContents xs tabNb
printXmlContents (Bold x:xs) tabNb =
  printXmlTags "bold" x ++
  printXmlContents xs tabNb
printXmlContents (Code x:xs) tabNb =
  printXmlTags "code" x ++
  printXmlContents xs tabNb
printXmlContents (TextElement x:xs) tabNb =
  x ++ printXmlContents xs tabNb
printXmlContents (Link (url, content):xs) tabNb =
  printLinkContents (url, content) xs tabNb
printXmlContents (Image (url, content):xs) tabNb =
  printImageContents (url, content) xs tabNb
printXmlContents (CodeBlock content:xs) tabNb =
  printCodeBlockContents content xs tabNb
printXmlContents (List items:xs) tabNb =
  printListContents items xs tabNb

printSectionContents :: (String, [Content]) -> [Content] -> Int -> String
printSectionContents (secTitle, contents) xs tabNb =
  getIndentation tabNb ++ "<section title=\"" ++ secTitle ++ "\">\n" ++  
  printXmlContents contents (tabNb + 1) ++ 
  getIndentation tabNb ++ "</section>\n" ++
  printXmlContents xs tabNb

printLinkContents :: (String, Content) -> [Content] -> Int -> String
printLinkContents (url, content) xs tabNb =
  "<link url=\"" ++ url ++ "\">" ++
  printParagraphOnlyContents [content] (tabNb) ++
  "</link>" ++
  printXmlContents xs tabNb  

printImageContents :: (String, Content) -> [Content] -> Int -> String
printImageContents (url, content) xs tabNb =
  "<image url=\"" ++ url ++ "\">" ++
  printParagraphOnlyContents [content] (tabNb) ++
  "</image>" ++
  printXmlContents xs tabNb  

printParagraphOnlyContents :: [Content] -> Int -> String
printParagraphOnlyContents [] _ = ""
printParagraphOnlyContents (Paragraph (subContent):_) tabNb =
  printXmlContents subContent (tabNb + 1)
printParagraphOnlyContents _ _ = ""

printListContents:: [Item] -> [Content] -> Int -> String
printListContents items xs tabNb =
  getIndentation tabNb ++ "<list>\n" ++
  printXmlListItems items (tabNb + 1) ++
  getIndentation tabNb ++ "</list>\n" ++
  printXmlContents xs tabNb

printXmlListItems :: [Item] -> Int -> String
printXmlListItems [] _ = ""
printXmlListItems (Item contents:xs) tabNb =
  getIndentation tabNb ++
  "<paragraph>" ++
  printXmlContents contents (tabNb + 1) ++
  "</paragraph>\n" ++
  printXmlListItems xs tabNb

printCodeBlockContents :: Content -> [Content] -> Int -> String
printCodeBlockContents content xs tabNb =
  getIndentation tabNb ++ "<codeblock>\n" ++
  printXmlContents [content] (tabNb + 1) ++
  getIndentation tabNb ++ "</codeblock>\n" ++
  printXmlContents xs tabNb

getIndentation :: Int -> String
getIndentation 0 = ""
getIndentation tabNb = "    " ++ getIndentation (tabNb - 1)

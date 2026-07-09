{-
-- EPITECH PROJECT, 2025
-- pandoc
-- File description:
-- XMLParser
-}

module Parser.XML
  ( parseXML
  ) where

import Config
import qualified Parser.Base as P

import Control.Applicative
import Data.Maybe (mapMaybe)
import Data.Char (isAlphaNum)


-- Define the XML data type
data XmlValue
  = XmlText String
  | XmlElement String [(String, String)] [XmlValue]
  deriving (Show, Eq)

-- Parse a full XML document into a Document
parseXML :: String -> Maybe Document
parseXML input = case P.runParser xmlParser input of
  Just (xml, "") -> xmlToDocument xml
  _              -> Nothing

-- Top-level parser: parse the entire XML input and ensure all input is consumed
xmlParser :: P.Parser XmlValue
xmlParser = do
  P.parseSpaces
  val <- xmlValue
  P.parseSpaces
  endOfInput
  return val

-- Ensure input is fully consumed
endOfInput :: P.Parser ()
endOfInput = P.Parser $ \rest ->
  case rest of
    "" -> Just ((), "")
    _  -> Nothing

-- Parse an XML value (element or text)
xmlValue :: P.Parser XmlValue
xmlValue = xmlElement <|> xmlText

-- Parse plain text (until a '<')
xmlText :: P.Parser XmlValue
xmlText = XmlText <$> P.parseSome (P.Parser $ \s -> case s of
  (c:cs) | c /= '<' -> Just (c, cs)
  _                 -> Nothing)

-- Parse an XML element with optional attributes and children
xmlElement :: P.Parser XmlValue
xmlElement = do
  name <- openTag
  attrs <- P.parseMany attribute
  _ <- P.symbol '>'
  children <- parseChildren
  closeTag name
  return $ XmlElement name attrs children

-- Open a tag: parse <tagName
openTag :: P.Parser String
openTag = do
  _ <- P.symbol '<'
  name <- tagName
  return name

-- Parse all children inside the element
parseChildren :: P.Parser [XmlValue]
parseChildren = P.parseMany childValue
  where
    childValue = (XmlText <$> P.parseSome (P.satisfy (/= '<')))
             <|> xmlElement

-- Close a tag: parse </tagName>
closeTag :: String -> P.Parser ()
closeTag name = do
  _ <- P.parseString "</"
  _ <- P.parseString name
  _ <- P.parseChar '>'
  _ <- optional P.parseNewLine
  return ()

-- Parse tag name (alphanumeric)
tagName :: P.Parser String
tagName = P.parseSome (P.Parser $ \s -> case s of
  (c:cs) | isAlphaNum c -> Just (c, cs)
  _                     -> Nothing)

-- Parse an attribute inside a tag
attribute :: P.Parser (String, String)
attribute = do
  P.parseSpaces
  key <- tagName
  _ <- P.symbol '='
  _ <- P.symbol '"'
  val <- P.parseMany (P.Parser $ \s -> case s of
    (c:cs) | c /= '"' -> Just (c, cs)
    _                 -> Nothing)
  _ <- P.symbol '"'
  return (key, val)

-- Convert parsed XmlValue to Document (Config.hs)
xmlToDocument :: XmlValue -> Maybe Document
xmlToDocument (XmlElement "document" _ children) = do
  headerElem <- findElement "header" children
  bodyElems <- findElement "body" children
  header <- xmlToHeader headerElem
  content <- mapM xmlToContent (childrenOf bodyElems)
  return $ Document header content
xmlToDocument _ = Nothing

-- Convert XML header to Header structure
xmlToHeader :: XmlValue -> Maybe Header
xmlToHeader (XmlElement "header" attrs children) = do
  _title <- lookup "title" attrs
  let _author = getTextFromTag "author" children
      _date   = getTextFromTag "date" children
  return $ Header _title _author _date
xmlToHeader _ = Nothing

-- Convert XML content into Content data structure
xmlToContent :: XmlValue -> Maybe Content
xmlToContent (XmlElement "paragraph" _ children) =
  Paragraph <$> mapM xmlToInline children
xmlToContent (XmlElement "section" attrs children) = do
  contents <- mapM xmlToContent children
  return $ Section (maybe "" id (lookup "title" attrs), contents)
xmlToContent (XmlElement "codeblock" _ children) =
  Just $ CodeBlock (Paragraph (flattenXmlContent children))
xmlToContent (XmlElement "list" _ items) =
  Just $ List (mapMaybe xmlToItem items)
xmlToContent _ = Nothing

flattenXmlContent :: [XmlValue] -> [Content]
flattenXmlContent = concatMap flatten

flatten :: XmlValue -> [Content]
flatten (XmlText s) = [TextElement s]
flatten (XmlElement name attrs children) = case name of
  "paragraph" -> flattenXmlContent children
  "bold"      -> parseInline Bold children
  "italic"    -> parseInline Italic children
  "code"      -> parseInline Code children
  "link"      -> parseLink attrs children
  "image"     -> parseImage attrs children
  _           -> []

parseInline :: (String -> Content) -> [XmlValue] -> [Content]
parseInline constructor [XmlText s] = [constructor s]
parseInline _ _ = []

parseLink :: [(String, String)] -> [XmlValue] -> [Content]
parseLink attrs [XmlText s] =
  case lookup "url" attrs of
    Just url -> [Link (url, Paragraph [TextElement s])]
    Nothing  -> []
parseLink _ _ = []

parseImage :: [(String, String)] -> [XmlValue] -> [Content]
parseImage attrs [XmlText s] =
  case lookup "url" attrs of
    Just url -> [Image (url, Paragraph [TextElement s])]
    Nothing  -> []
parseImage _ _ = []

xmlToInline :: XmlValue -> Maybe Content
xmlToInline (XmlText s) = Just $ TextElement s
xmlToInline (XmlElement "bold" _ [XmlText s]) = Just $ Bold s
xmlToInline (XmlElement "italic" _ [XmlText s]) = Just $ Italic s
xmlToInline (XmlElement "code" _ [XmlText s]) = Just $ Code s
xmlToInline (XmlElement "link" attrs [XmlText txt]) = do
  url <- lookup "url" attrs
  return $ Link (url, Paragraph [TextElement txt])
xmlToInline (XmlElement "image" attrs [XmlText txt]) = do
  url <- lookup "url" attrs
  return $ Image (url, Paragraph [TextElement txt])
xmlToInline _ = Nothing

-- Convert XML paragraph to Item
xmlToItem :: XmlValue -> Maybe Item
xmlToItem (XmlElement "paragraph" _ children) =
  Item <$> mapM xmlToInline children
xmlToItem _ = Nothing

-- Helpers
getTextFromTag :: String -> [XmlValue] -> Maybe String
getTextFromTag tag = foldr (\x acc -> case x of
  XmlElement name _ [XmlText val] | name == tag -> Just val
  _ -> acc) Nothing

findElement :: String -> [XmlValue] -> Maybe XmlValue
findElement name = foldr (\x acc -> case x of
  XmlElement n _ _ | n == name -> Just x
  _ -> acc) Nothing

childrenOf :: XmlValue -> [XmlValue]
childrenOf (XmlElement _ _ cs) = cs
childrenOf _ = []

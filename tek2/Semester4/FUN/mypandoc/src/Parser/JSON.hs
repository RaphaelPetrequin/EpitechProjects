{-
-- EPITECH PROJECT, 2025
-- pandoc
-- File description:
-- JSONParser
-}

module Parser.JSON
  ( parseJSON
  ) where

import Config
import Parser.Base

data JsonValue
  = JsonString String
  | JsonNumber Double
  | JsonBool Bool
  | JsonNull
  | JsonArray [JsonValue]
  | JsonObject [(String, JsonValue)]
  deriving (Show, Eq)

-- JSON parser that return a struct
parseJSON :: String -> Maybe Document
parseJSON input = parseJsonValue input >>= jsonToDocument

jsonToDocument :: JsonValue -> Maybe Document
jsonToDocument (JsonObject obj) = do
  JsonObject hdr <- lookup "header" obj
  header <- jsonToHeader (JsonObject hdr)
  JsonArray body <- lookup "body" obj
  content <- mapM jsonToContent body
  return $ Document header (concat content)
jsonToDocument _ = Nothing

jsonToHeader :: JsonValue -> Maybe Header
jsonToHeader (JsonObject obj) = do
  JsonString _title <- lookup "title" obj
  let _author = case lookup "author" obj of
        Just (JsonString a) -> Just a
        _ -> Nothing
  let _date = case lookup "date" obj of
        Just (JsonString d) -> Just d
        _ -> Nothing
  return $ Header _title _author _date
jsonToHeader _ = Nothing

jsonToContent :: JsonValue -> Maybe [Content]
jsonToContent (JsonArray arr) = do
  inlines <- mapM jsonToInline arr
  return [Paragraph inlines]
jsonToContent (JsonObject [("section", JsonObject s)]) = do
  JsonString _title <- lookup "title" s
  JsonArray inner <- lookup "content" s
  blocks <- mapM jsonToContent inner
  return [Section (_title, concat blocks)]
-- jsonToContent (JsonObject [("codeblock", val)]) = do
--   content <- jsonToContent val
--   case content of
--     [Paragraph [single]] -> Just [CodeBlock (single)]
--     multiple -> Just [CodeBlock (Paragraph multiple)]

jsonToContent (JsonObject [("codeblock", JsonArray arr)]) = do
  subContent <- mapM jsonToContent arr
  return [CodeBlock (Paragraph (concat subContent))]
jsonToContent (JsonObject [("list", JsonArray items)]) = do
  parsedItems <- mapM jsonToItem items
  return [List parsedItems]
jsonToContent obj =
  case jsonToInline obj of
    Just content -> return [content]
    Nothing -> Nothing

jsonToInline :: JsonValue -> Maybe Content
jsonToInline (JsonString s)
 = Just $ TextElement s
jsonToInline (JsonObject [("bold", JsonString s)])
 = Just $ Bold s
jsonToInline (JsonObject [("italic", JsonString s)])
 = Just $ Italic s
jsonToInline (JsonObject [("code", JsonString s)])
 = Just $ Code s
jsonToInline (JsonObject [("link", JsonObject o)]) = do
  JsonString url <- lookup "url" o
  JsonArray content <- lookup "content" o
  inner <- mapM jsonToInline content
  return $ Link (url, Paragraph inner)
jsonToInline (JsonObject [("image", JsonObject o)]) = do
  JsonString url <- lookup "url" o
  JsonArray alt <- lookup "alt" o
  inner <- mapM jsonToInline alt
  return $ Image (url, Paragraph inner)
jsonToInline _ = Nothing

jsonToItem :: JsonValue -> Maybe Item
jsonToItem (JsonArray contents) = do
  inner <- mapM jsonToInline contents
  return $ Item inner
jsonToItem _ = Nothing

nospace :: Parser a -> Parser a
nospace p = parseSpaces *> p <* parseSpaces

jsonString :: Parser JsonValue
jsonString = JsonString <$> (char '"' *> manyTill charLiteral (char '"'))

charLiteral :: Parser Char
charLiteral = satisfy (/= '"')

jsonNull :: Parser JsonValue
jsonNull = string "null" *> pure JsonNull

jsonBool :: Parser JsonValue
jsonBool = (string "true" *> pure (JsonBool True))
       <|> (string "false" *> pure (JsonBool False))

jsonArray :: Parser JsonValue
jsonArray =
  JsonArray <$> (
    char '[' *> parseSpaces *> elements <* parseSpaces <* char ']'
  )
  where
    elements = sepBy (nospace jsonValue) (char ',')

jsonObject :: Parser JsonValue
jsonObject =
  JsonObject <$> (char '{' *> parseSpaces *> pairs <* parseSpaces <* char '}')
  where
    pair = do
      JsonString key <- nospace jsonString
      _ <- nospace (char ':')
      value <- jsonValue
      return (key, value)
    pairs = sepBy (nospace pair) (char ',')

jsonValue :: Parser JsonValue
jsonValue = nospace $
      jsonString
  <|> jsonNull
  <|> jsonBool
  <|> jsonArray
  <|> jsonObject

parseJsonValue :: String -> Maybe JsonValue
parseJsonValue input = case runParser jsonValue input of
  Just (val, "") -> Just val
  _ -> Nothing

sepBy :: Parser a -> Parser sep -> Parser [a]
sepBy p sep = (:) <$> p <*> many (sep *> p) <|> pure []

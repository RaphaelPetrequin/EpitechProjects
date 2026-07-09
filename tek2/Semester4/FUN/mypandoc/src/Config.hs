{-
-- EPITECH PROJECT, 2025
-- compressor
-- File description:
-- Config
-}

module Config
    ( Format(..)
    , Options(..)
    , Document(..)
    , Header(..)
    , Content(..)
    , Item(..)
    ) where

data Format = XML | JSON | Markdown
  deriving (Show, Eq)

data Options = Options
  { iFile   :: FilePath       -- Mandatory
  , oFormat :: Format         -- Mandatory
  , oFile   :: Maybe FilePath
  , iFormat :: Maybe Format
  } deriving (Show, Eq)

data Header = Header
  { title   :: String
  , author  :: Maybe String
  , date    :: Maybe String
  } deriving (Show, Eq)

data Content
  = TextElement String
  | Italic String
  | Bold String
  | Code String
  | Link (String, Content)
  | Image (String, Content)
  | Paragraph [Content]
  | Section (String, [Content])
  | CodeBlock Content
  | List [Item]
  deriving (Show, Eq)

data Item = Item [Content] deriving (Show, Eq)
data Document = Document Header [Content] deriving (Show, Eq)

{-
-- EPITECH PROJECT, 2025
-- pandoc
-- File description:
-- Pandoc
-}

module Pandoc(pandoc) where

import Lib

pandoc :: Options -> IO ()
pandoc options = do
  file <- readFile (iFile options)
  case parseInput options file of
    Nothing  -> hPutStrLn stderr "Error: Failed to parse file."
      >> exitWith (ExitFailure 84)
    Just doc -> case oFile options of
      Just path -> writeFile path (formating (oFormat options) doc)
      Nothing   -> hPutStrLn stdout (formating (oFormat options) doc)

-- Parse input file based on input format
parseInput :: Options -> String -> Maybe Document
parseInput opts content =
  case iFormat opts of
    Just fmt -> parsing fmt content
    Nothing  -> Nothing

-- Parse the doc string using the write parser
parsing :: Format -> String -> Maybe Document
parsing XML s = parseXML s
parsing JSON s = parseJSON s
parsing Markdown s = parseMarkdown s

-- Formate the doc corresponding to the right format
formating :: Format -> Document -> String
formating XML d = formatingXML d
formating JSON d = formatingJSON d
formating Markdown d = formatingMarkdown d

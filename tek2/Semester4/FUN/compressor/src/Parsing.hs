{-
-- EPITECH PROJECT, 2025
-- compressor
-- File description:
-- Parsing
-}

module Parsing (parseFile) where

import Text.Read (readMaybe)
import Config(Point(..), Color(..), Pixel(..), In(..))

parseLine :: String -> Maybe Pixel
parseLine line =
  case words line of
    [pointT, colorT] ->
      let point = readMaybe pointT :: Maybe (Int, Int)
          color = readMaybe colorT :: Maybe (Double, Double, Double)
      in case (point, color) of
        (Just (x, y), Just (r, g, b)) -> Just (Pixel (Point x y) (Color r g b))
        _ -> Nothing
    _ -> Nothing

parseFile :: String -> Maybe In
parseFile content = fmap In (mapM parseLine (lines content))

{-
-- EPITECH PROJECT, 2025
-- wolfram
-- File description:
-- GetOpts
-}

module GetOpts (getOpts) where

import Config

getOpts :: Conf -> [String] -> Maybe Conf
getOpts conf [] = if rule conf == Nothing then Nothing else Just conf
getOpts conf ("--rule":value:xs) =
    case reads value of
        [(r, "")] | r >= 0 && r <= 255 -> getOpts conf { rule = Just r } xs
        _ -> Nothing
getOpts conf ("--start":value:xs) =
    case reads value of
        [(s, "")] | s >= 0 -> getOpts conf { start = s } xs
        _ -> Nothing
getOpts conf ("--lines":value:xs) =
    case reads value of
        [(l, "")]  | l >= 0 -> getOpts conf { numLines = Just l } xs
        _ -> Nothing
getOpts conf ("--window":value:xs) =
    case reads value of
        [(w, "")]  | w >= 0 -> getOpts conf { window = w } xs
        _ -> Nothing
getOpts conf ("--move":value:xs) =
    case reads value of
        [(m, "")] -> getOpts conf { move = m } xs
        _ -> Nothing
getOpts _ _ = Nothing

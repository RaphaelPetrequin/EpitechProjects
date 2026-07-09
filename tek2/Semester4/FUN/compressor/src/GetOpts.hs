{-
-- EPITECH PROJECT, 2025
-- compressor
-- File description:
-- GetOpts
-}

module GetOpts (getOpts) where

import Config

getOpts' :: Options -> [String] -> Maybe Options
getOpts' (Options n l f i) []
    | n >= 0, l >= 0, not (null f), null i = Just (Options n l f i)
    | n >= 0, l >= 0, null f, not (null i) = Just (Options n l f i)
    | otherwise = Nothing
getOpts' opts ("-n":value:xs) =
    case reads value of
        [(r, "")] | r >= 0 -> getOpts' opts { numColors = r } xs
        _ -> Nothing
getOpts' opts ("-l":value:xs) =
    case reads value of
        [(s, "")] | s >= 0 -> getOpts' opts { limit = s } xs
        _ -> Nothing
getOpts' opts ("-f":value:xs)
    | not (null value) = getOpts' opts { fPath = value } xs
    | otherwise = Nothing
getOpts' opts ("-i":value:xs)
    | not (null value) = getOpts' opts { iPath = value } xs
    | otherwise = Nothing
getOpts' _ _ = Nothing

getOpts :: [String] -> Maybe Options
getOpts args = getOpts' (Options (-1) (-1) "" "") args

{-
-- EPITECH PROJECT, 2025
-- GLaDOS
-- File description:
-- String helpers to keep runtime strings C-like
-}

module Util.String (
    mkRuntimeString,
    runtimeContent,
    runtimeLength,
    appendRuntimeStrings,
    appendCharLeft,
    appendCharRight,
    repeatRuntimeString,
    removeSubstring,
    removeCharOccurrences,
    divideRuntimeString,
) where

import           Data.List (isPrefixOf)
import           VM.Type   (RuntimeString (..))

mkRuntimeString :: String -> RuntimeString
mkRuntimeString s = RuntimeString s (length s)

runtimeContent :: RuntimeString -> String
runtimeContent = rsContent

runtimeLength :: RuntimeString -> Int
runtimeLength = rsLength

appendRuntimeStrings :: RuntimeString -> RuntimeString -> RuntimeString
appendRuntimeStrings (RuntimeString a lenA) (RuntimeString b lenB) =
    RuntimeString (a ++ b) (lenA + lenB)

appendCharRight :: RuntimeString -> Char -> RuntimeString
appendCharRight (RuntimeString content len) c = RuntimeString (content ++ [c]) (len + 1)

appendCharLeft :: Char -> RuntimeString -> RuntimeString
appendCharLeft c (RuntimeString content len) = RuntimeString (c : content) (len + 1)

repeatRuntimeString :: RuntimeString -> Int -> RuntimeString
repeatRuntimeString _ times | times <= 0 = mkRuntimeString ""
repeatRuntimeString (RuntimeString content len) times =
    RuntimeString (concat (replicate times content)) (len * times)

removeSubstring :: RuntimeString -> RuntimeString -> RuntimeString
removeSubstring source@(RuntimeString content _) (RuntimeString sub subLen)
    | subLen <= 0 = source
    | otherwise =
        let stripped = go content
         in RuntimeString stripped (length stripped)
  where
    go [] = []
    go str@(c : cs) =
        if sub `isPrefixOf` str
            then go (drop subLen str)
            else c : go cs

removeCharOccurrences :: RuntimeString -> Char -> RuntimeString
removeCharOccurrences (RuntimeString content _) char =
    let filtered = filter (/= char) content
     in RuntimeString filtered (length filtered)

divideRuntimeString :: RuntimeString -> Int -> RuntimeString
divideRuntimeString (RuntimeString content len) divisor
    | divisor <= 0 = mkRuntimeString ""
    | otherwise =
        let takeLen = len `div` divisor
         in RuntimeString (take takeLen content) takeLen

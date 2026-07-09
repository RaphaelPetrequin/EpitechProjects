{-
-- EPITECH PROJECT, 2025
-- wolfram
-- File description:
-- Rules
-}

module Rules (applyRule) where

import Data.Bits (shiftR, (.&.))

getNewState :: Int -> Int -> [Char]
getNewState _rule index =
    case (_rule `shiftR` index) .&. 1 of
        1 -> "*"
        _ -> " "

applyRule :: Int -> [Char] -> [Char] -> [Char]
applyRule _rule ('*':'*':'*':xs) line =
    applyRule _rule ('*':'*':xs) (line ++ getNewState _rule 7)
applyRule _rule ('*':'*':' ':xs) line =
    applyRule _rule ('*':' ':xs) (line ++ getNewState _rule 6)
applyRule _rule ('*':' ':'*':xs) line =
    applyRule _rule (' ':'*':xs) (line ++ getNewState _rule 5)
applyRule _rule ('*':' ':' ':xs) line =
    applyRule _rule (' ':' ':xs) (line ++ getNewState _rule 4)
applyRule _rule (' ':'*':'*':xs) line =
    applyRule _rule ('*':'*':xs) (line ++ getNewState _rule 3)
applyRule _rule (' ':'*':' ':xs) line =
    applyRule _rule ('*':' ':xs) (line ++ getNewState _rule 2)
applyRule _rule (' ':' ':'*':xs) line =
    applyRule _rule (' ':'*':xs) (line ++ getNewState _rule 1)
applyRule _rule (' ':' ':' ':xs) line =
    applyRule _rule (' ':' ':xs) (line ++ getNewState _rule 0)
applyRule _ _ line = line ++ "  "

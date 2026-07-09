{-
-- EPITECH PROJECT, 2025
-- wolfram
-- File description:
-- Wolfram
-}

module Wolfram (wolfram) where

import Config (Conf(..), getRule, getNumLines, getWindow, getMove)
import Generate (generate, getNextGeneration, nextGeneration)

wolfram :: Conf -> [Char] -> [String]
wolfram conf line
    | getNumLines conf == Just 0 = []
    | getNumLines conf < Just 1  =
        nextGeneration (getWindow conf) (getMove conf) line :
        wolfram conf (generate (getRule conf) line)
    | otherwise =
        let (updatedConf, nextGen) = getNextGeneration conf line
        in nextGen : wolfram updatedConf (generate (getRule conf) line)

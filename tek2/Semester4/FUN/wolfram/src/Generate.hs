{-
-- EPITECH PROJECT, 2025
-- wolfram
-- File description:
-- Generate
-}

module Generate (generate
                ,getNextGeneration
                ,nextGeneration
                ,getFirstLine) where

import Config (Conf(..), getNumLines, setNumLines, getWindow, getMove)
import HandleLines (resizeLine, handleMoveFlag)
import Rules (applyRule)

moveIt :: [Char] -> Int -> [Char]
moveIt line _move
    | _move < 0 = moveIt (drop 1 line) (_move + 1)
    | _move > 0 = moveIt (" " ++ line) (_move - 1)
    | otherwise = line

getFirstLine :: Maybe Int -> Int -> Int -> [Char] -> [Char]
getFirstLine _rule 0 _move line =
    moveIt line _move
getFirstLine _rule _start _move line =
    getFirstLine _rule (_start - 1) _move (generate _rule (moveIt line _move))

nextGeneration :: Int -> Int -> [Char] -> [Char]
nextGeneration _window _move line =
    let offset = _window `div` 2 - (length line) `div` 2 + _move
        resizedLine = resizeLine (reverse (resizeLine (reverse line) offset))
        resizedMove = handleMoveFlag (resizedLine offset) _move
    in (init resizedMove)

getNextGeneration :: Conf -> [Char] -> (Conf, [Char])
getNextGeneration conf line =
    let updatedConf = case getNumLines conf of
            Just n -> setNumLines conf (Just (n - 1))
            Nothing -> conf
        nextGen = nextGeneration (getWindow conf) (getMove conf) line
    in (updatedConf, nextGen)

generate :: Maybe Int -> [Char] -> [Char]
generate (Just _rule) line = applyRule _rule line "  "
generate _ _ = "Will never happend"

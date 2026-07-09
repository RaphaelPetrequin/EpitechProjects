{-
-- EPITECH PROJECT, 2025
-- wolfram
-- File description:
-- Main
-}

module Main (main) where

import Lib
import System.IO (hPutStrLn, stderr)
import System.Exit (exitWith, ExitCode(..))

exitWithError :: IO ()
exitWithError =
    hPutStrLn stderr (
        "Error: Invalid arguments or missing --rule option.") >>
    hPutStrLn stderr (
        "Usage: ./wolfram --rule (0-255) " ++
        "[--start N] [--lines N] " ++
        "[--window N] [--move N]") >>
    exitWith (ExitFailure 84)

main :: IO ()
main = do
    args <- getArgs
    case getOpts defaultConf args of
        Just conf ->
            let _rule = getRule conf
                _start = getStart conf
                _move = getMove conf
                result = wolfram conf (getFirstLine _rule _start _move "  *  ")
            in putStr (unlines result)
        Nothing -> exitWithError

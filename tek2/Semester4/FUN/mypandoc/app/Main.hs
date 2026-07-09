{-
-- EPITECH PROJECT, 2025
-- compressor
-- File description:
-- Main
-}

module Main (main) where

import Lib
import Pandoc(pandoc)

usage :: String
usage = "USAGE: ./mypandoc -i iFile -f oFormat [-o oFile] [-e iFormat]\n\n" ++
        "    iFile\tinput file path\n" ++
        "    oFormat\toutput format (xml, json, markdown)\n" ++
        "    oFile\t(optional) output file path\n" ++
        "    iFormat\t(optional) input format (xml, json, markdown)"

main :: IO ()
main = do
  args <- getArgs
  opts <- getOpts args
  case opts of
    Just options -> pandoc options
    Nothing -> hPutStrLn stderr usage >> exitWith (ExitFailure 84)

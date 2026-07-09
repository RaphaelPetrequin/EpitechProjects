{-
-- EPITECH PROJECT, 2025
-- compressor
-- File description:
-- Lib
-}

module Lib
    ( Format(..)
    , Document(..)
    , Options(..)
    , ExitCode(..)
    , exitWith
    , hPutStrLn
    , stderr
    , stdout
    , getArgs
    , getOpts
    , parseXML
    , parseJSON
    , parseMarkdown
    , formatingXML
    , formatingJSON
    , formatingMarkdown
    ) where

-- System imports
import System.IO (hPutStrLn, stderr, stdout)
import System.Exit (exitWith, ExitCode(..))
import System.Environment (getArgs)

-- Structs
import GetOpts(getOpts)
import Config

-- Parsers
import Parser.XML (parseXML)
import Parser.JSON (parseJSON)
import Parser.Markdown (parseMarkdown)

-- Formating
import Formating.XML (formatingXML)
import Formating.JSON (formatingJSON)
import Formating.Markdown (formatingMarkdown)

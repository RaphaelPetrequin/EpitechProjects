{-
-- EPITECH PROJECT, 2025
-- compressor
-- File description:
-- Lib
-}

module Lib
    ( Options(..)
    , Point(..)
    , Color(..)
    , Pixel(..)
    , In(..)
    , Cluster(..)
    , Out(..)
    , ExitCode(..)
    , IOException
    , DynamicImage
    , readImage
    , try
    , exitWith
    , getArgs
    , getOpts
    , parseFile
    , compressor
    , bonus
    ) where

import Control.Exception (try, IOException)
import System.Exit (exitWith, ExitCode(..))
import System.Environment (getArgs)
import Codec.Picture (readImage, DynamicImage)
import Config(
    Options(..), Point(..), Color(..), Pixel(..), In(..), Cluster(..), Out(..))
import GetOpts(getOpts)
import Parsing(parseFile)
import Compressor (compressor)
import Bonus (bonus)

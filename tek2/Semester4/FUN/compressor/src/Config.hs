{-
-- EPITECH PROJECT, 2025
-- compressor
-- File description:
-- Config
-}

module Config
    ( Options(..)
    , Point(..)
    , Color(..)
    , Pixel(..)
    , In(..)
    , Cluster(..)
    , Out(..)
    ) where

-- Options of args
data Options = Options
  { numColors   :: Int
  , limit       :: Double
  , fPath    :: String
  , iPath     :: String
  } deriving (Show, Eq)

-- Representing a point as a tuple of two integers (x, y)
data Point = Point Int Int deriving (Show, Eq)
-- Representing a color as a tuple of three Int values (RGB)
data Color = Color Double Double Double deriving (Show, Eq)
-- Pixel is a tuple of points and colors
data Pixel = Pixel Point Color deriving (Show, Eq)
-- IN is a sequence of Pixel
data In = In [Pixel] deriving (Show, Eq)
-- Representing a cluster as a color followed by a list of Pixels
data Cluster = Cluster Color [Pixel] deriving (Show, Eq)
-- OUT is a list of clusters
data Out = Out [Cluster] deriving (Show, Eq)

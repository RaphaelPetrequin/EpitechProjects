{-
-- EPITECH PROJECT, 2025
-- compressor
-- File description:
-- FormatOutput
-}

module FormatOutput (formatOutput) where

import Config(Point(..), Color(..), Pixel(..), Cluster(..), Out(..))

import Data.List (intercalate)

roundEven :: Double -> Int
roundEven nb =
  let intPart = floor nb
  in if nb - fromIntegral intPart > 0.5 then intPart + 1 else intPart

formatOutput :: Out -> String
formatOutput (Out clust) = intercalate "\n" $ concatMap formatCluster clust
  where
    formatCluster (Cluster (Color r g b) pixels) =
      [ "--"
      , "(" ++ show (roundEven r) ++ "," ++ show (roundEven g)
      ++ "," ++ show (roundEven b) ++ ")", "-"
      ] ++ map formatPixel pixels
    formatPixel (Pixel (Point x y) (Color r g b)) =
      "(" ++ show x ++ "," ++ show y ++ ") (" ++ show (roundEven r) ++ ","
      ++ show (roundEven g) ++ "," ++ show (roundEven b) ++ ")"

{-
-- EPITECH PROJECT, 2025
-- compressor
-- File description:
-- Compressor
-}

module Compressor (compressor) where

import Config(Options(..), Color(..), Pixel(..), Cluster(..), In(..), Out(..))
import FormatOutput (formatOutput)
import Parsing (parseFile)
import Data.List (minimumBy)
import Data.Ord (comparing)
import System.Random (randomRIO)
import Control.Monad (replicateM)

distance :: Color -> Color -> Double
distance (Color x1 y1 z1) (Color x2 y2 z2) =
  sqrt $ ((x2 - x1) ** 2) + ((y2 - y1) ** 2) + ((z2 - z1) ** 2)

closestCluster :: [Color] -> Color -> Color
closestCluster clusters color =
  minimumBy (comparing (distance color)) clusters

colorOf :: Pixel -> Color
colorOf (Pixel _ c) = c

groupByCluster :: [(Color, Pixel)] -> [Color] -> [(Color, [Pixel])]
groupByCluster assignments clusters =
  [ (c, [p | (c', p) <- assignments, c == c']) | c <- clusters ]

assignClusters :: [Color] -> [Pixel] -> [Cluster]
assignClusters clusters pixels =
  let assignments = [(closestCluster clusters (colorOf p), p) | p <- pixels]
      grouped = groupByCluster assignments clusters
  in map (uncurry Cluster) grouped

meanColor :: [Color] -> Color
meanColor colors =
  let
      accumulate (r, g, b, n) (Color r' g' b') =
        (r + r', g + g', b + b', n + 1)
      (rSum, gSum, bSum, count) =
        foldl accumulate (0, 0, 0, 0) colors
  in if count == 0
     then Color 0 0 0
     else Color (rSum / count) (gSum / count) (bSum / count)

computeCentroid :: [Pixel] -> Color
computeCentroid pixels = meanColor (map colorOf pixels)

updateClusters :: [Cluster] -> [Color]
updateClusters clusters = map computeNewCentroid clusters
  where
    computeNewCentroid (Cluster _ pixels) = computeCentroid pixels

kmeans :: [Color] -> [Pixel] -> Double -> [Color]
kmeans clusters pixels epsilon =
  let newClusters = updateClusters (assignClusters clusters pixels)
  in if maximum (zipWith distance clusters newClusters) < epsilon
     then newClusters
     else kmeans newClusters pixels epsilon

selectRandom :: Int -> [a] -> IO [a]
selectRandom n xs = do
  indices <- replicateM n (randomRIO (0, length xs - 1))
  return [xs !! i | i <- indices]

compressor :: Options -> String -> IO ()
compressor opt content = case parseFile content of
  Just (In input) -> do
    let colors = map (\(Pixel _ c) -> c) input
    initialClusters <- selectRandom (numColors opt) colors
    let finalClusters = kmeans initialClusters input (limit opt)
        output = Out (assignClusters finalClusters input)
    putStrLn $ formatOutput output
  Nothing -> putStrLn $ "wrong format for " ++ fPath opt ++ " file."

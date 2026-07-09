{-
-- EPITECH PROJECT, 2025
-- compressor
-- File description:
-- Bonus
-}

module Bonus (bonus) where

-- import Data.List (sortBy)
import Config (Options(..))
import Compressor (compressor)
import Codec.Picture ( Image(..)
                     , PixelRGB8(..)
                     , DynamicImage
                     , convertRGB8
                     , imageWidth
                     , imageHeight
                     , pixelAt)

-- sortPixelsByRed :: [PixelRGB8] -> [PixelRGB8]
-- sortPixelsByRed = sortBy compareRed
--   where
--     compareRed :: PixelRGB8 -> PixelRGB8 -> Ordering
--     compareRed (PixelRGB8 r1 _ _) (PixelRGB8 r2 _ _) = compare r1 r2

getPixelsWithCoords :: Image PixelRGB8 -> [((Int, Int), PixelRGB8)]
getPixelsWithCoords img =
  [((x, y), pixelAt img x y) |
  y <- [0 .. imageHeight img - 1],
  x <- [0 .. imageWidth img - 1]]

writePixels :: FilePath -> Image PixelRGB8 -> IO FilePath
writePixels outputFile img =
  let pixelsWithCoords = getPixelsWithCoords img
      formattedPixels = map (\((x, y), PixelRGB8 r g b) ->
                              "(" ++ show x ++ "," ++ show y ++ ") ("
                              ++ show r ++ "," ++ show g ++ "," ++ show b
                              ++ ")") pixelsWithCoords
  in writeFile outputFile (unlines formattedPixels) >> return outputFile

bonus :: Options -> DynamicImage -> IO ()
bonus opt image = do
  outputFile <- writePixels "image.myoutput" (convertRGB8 image)
  result <- readFile outputFile
  compressor opt result

{-
-- EPITECH PROJECT, 2025
-- compressor
-- File description:
-- Main
-}

module Main (main) where

import Lib
type Results = (Either IOException String, Either String DynamicImage)

usage :: String
usage = "USAGE: ./imageCompressor -n N -l L [-f F -i I]\n\n" ++
        "    N\tnumber of colors in the final image\n" ++
        "    L\tconvergence limit\n" ++
        "    F\tpath to the file containing the colors of the pixels\n" ++
        "    I\tpath to the image to compress [BONUS]"

checkResult :: Results -> (Maybe String, Maybe DynamicImage)
checkResult (fResult, iResult) = case (fResult, iResult) of
    (Right content, Left _) -> (Just content, Nothing)  -- filePath exists
    (Left _, Right content) -> (Nothing, Just content)  -- imgPath exists
    _ -> (Nothing, Nothing)                             -- both don't exist

handleResults :: Options -> Results -> IO ()
handleResults opt results =
  case checkResult results of
    (Just content, Nothing) -> compressor opt content
    (Nothing, Just content) -> bonus opt content
    _ -> putStrLn "file not found." >> exitWith (ExitFailure 84)

readInputs :: Options -> IO Results
readInputs opt = do
  fRes <- try (readFile (fPath opt))
  iRes <- readImage (iPath opt)
  return (fRes, iRes)

main :: IO ()
main = do
  args <- getArgs
  case getOpts args of
    Just opt -> do
      results <- readInputs opt
      handleResults opt results
    Nothing -> putStrLn usage >> exitWith (ExitFailure 84)

{-
-- EPITECH PROJECT, 2025
-- compressor
-- File description:
-- GetOpts
-}

module GetOpts (getOpts) where

import Options.Applicative
import Config
import qualified Options.Applicative as Opts
import Control.Exception (try, SomeException)


getFormatFromContent :: String -> Maybe Format
getFormatFromContent ('<':_) = Just XML
getFormatFromContent ('{':_) = Just JSON
getFormatFromContent ('-':_) = Just Markdown
getFormatFromContent _       = Nothing

getOpts :: [String] -> IO (Maybe Options)
getOpts args =
  case execParserPure defaultPrefs optsInfo args of
    Success result -> handleFile result
    _ -> return Nothing  -- Error: invalid options

-- Handle file reading and format detection
handleFile :: Options -> IO (Maybe Options)
handleFile result = do
  let file = iFile result
  content <- try (readFile file) :: IO (Either SomeException String)
  case content of 
    Left _ -> return Nothing
    Right fileContent -> 
      handleFormat (getFormatFromContent fileContent) result

-- Handle the detected format logic
handleFormat :: Maybe Format -> Options -> IO (Maybe Options)
handleFormat detectedFormat result =
  case detectedFormat of
    Just fmt
      | iFormat result == Nothing ->
          return $ Just (result { iFormat = Just fmt })
      | iFormat result /= Just fmt ->
          return Nothing       -- Error: declared format mismatch
    Nothing -> return Nothing  -- Error: couldn't detect format
    _ -> return $ Just result  -- Either the formats match or iFormat is already set

optsInfo :: ParserInfo Options
optsInfo = info (optionsParser <**> helper)
    ( fullDesc
   <> progDesc "Compress documents in various formats"
   <> Opts.header "compressor - a simple document compressor" )

optionsParser :: Parser Options
optionsParser = Options
    <$> strOption ( long "input" <> short 'i'
    <> metavar "INPUT" <> help "Input file" )
    <*> option validateFormat ( long "output-format" <> short 'f'
    <> metavar "FORMAT" <> help "Output format (xml | json | markdown)" )
    <*> optional (strOption ( long "output" <> short 'o'
    <> metavar "OUTPUT" <> help "Output file" ))
    <*> optional (option validateFormat ( long "input-format" <> short 'e'
    <> metavar "FORMAT" <> help "Input format (xml | json | markdown)" ))

validateFormat :: ReadM Format
validateFormat = eitherReader $ \fmt -> case fmt of
    "xml"      -> Right XML
    "json"     -> Right JSON
    "markdown" -> Right Markdown
    _          -> Left "Format must be one of: xml, json, markdown"

{-
-- EPITECH PROJECT, 2025
-- GLaDOS
-- File description:
-- Version information from release.json
-}
{-# LANGUAGE DeriveGeneric #-}

module Version (
    ReleaseInfo (..),
    loadReleaseInfo,
    getFormatVersion,
    getMagicNumber,
    releaseInfoPath,
) where

import           Data.Aeson         (FromJSON, eitherDecodeStrict)
import qualified Data.ByteString    as BS
import           Data.Word          (Word8)
import           GHC.Generics       (Generic)
import           System.Directory   (doesFileExist)
import           System.Environment (getExecutablePath)
import           System.FilePath    (takeDirectory, (</>))

data ReleaseInfo = ReleaseInfo
    { version     :: String
    , name        :: String
    , description :: String
    }
    deriving (Show, Eq, Generic)

instance FromJSON ReleaseInfo

releaseInfoPath :: IO FilePath
releaseInfoPath = do
    exePath <- getExecutablePath
    let exeDir = takeDirectory exePath
    let paths =
            [ exeDir </> "ReleaseNotes" </> "release.json"
            , exeDir </> ".." </> "ReleaseNotes" </> "release.json"
            , "ReleaseNotes" </> "release.json"
            , "release.json"
            ]
    findFirst paths
  where
    findFirst [] = return "ReleaseNotes/release.json"
    findFirst (p : ps) = do
        exists <- doesFileExist p
        if exists then return p else findFirst ps

loadReleaseInfo :: IO (Either String ReleaseInfo)
loadReleaseInfo = do
    path <- releaseInfoPath
    exists <- doesFileExist path
    if exists
        then do
            content <- BS.readFile path
            return $ eitherDecodeStrict content
        else return $ Left $ "release.json not found at: " ++ path

getFormatVersion :: ReleaseInfo -> Word8
getFormatVersion info =
    case parseVersion (version info) of
        Just (major, minor, _) -> fromIntegral (major * 16 + minor)
        Nothing                -> 1

parseVersion :: String -> Maybe (Int, Int, Int)
parseVersion s = case break (== '.') s of
    (major, '.' : rest) -> case break (== '.') rest of
        (minor, '.' : patch) -> Just (read major, read minor, read patch)
        _                    -> Nothing
    _ -> Nothing

getMagicNumber :: BS.ByteString
getMagicNumber = BS.pack [0x47, 0x4C, 0x41, 0x44]

{-
-- EPITECH PROJECT, 2025
-- GLaDOS
-- File description:
-- ELF64 binary format writer for Linux x86_64
-}

module Native.ELF (
    writeELF,
    ELFError (..),
) where

import           System.Exit    (ExitCode (..))
import           System.IO      (hGetContents)
import           System.Process (StdStream (CreatePipe), createProcess, shell,
                                 std_out, waitForProcess)

data ELFError
    = AssemblyFailed String
    | LinkFailed String
    | WriteError String
    deriving (Eq, Show)

writeELF :: FilePath -> FilePath -> IO (Either ELFError ())
writeELF asmPath outPath = do
    let objPath = outPath ++ ".o"
    assembleResult <- assembleNasm asmPath objPath
    case assembleResult of
        Left err -> return $ Left err
        Right () -> do
            linkResult <- linkLD objPath outPath
            case linkResult of
                Left err -> return $ Left err
                Right () -> return $ Right ()

assembleNasm :: FilePath -> FilePath -> IO (Either ELFError ())
assembleNasm asmPath objPath = do
    let cmd = "nasm -f elf64 -o " ++ objPath ++ " " ++ asmPath ++ " 2>&1"
    result <- runCommand cmd
    case result of
        (0, _)   -> return $ Right ()
        (_, out) -> return $ Left $ AssemblyFailed out

linkLD :: FilePath -> FilePath -> IO (Either ELFError ())
linkLD objPath outPath = do
    let cmd = "ld -o " ++ outPath ++ " " ++ objPath ++ " 2>&1"
    result <- runCommand cmd
    case result of
        (0, _)   -> return $ Right ()
        (_, out) -> return $ Left $ LinkFailed out

runCommand :: String -> IO (Int, String)
runCommand cmd = do
    (_, Just hout, _, ph) <- createProcess (shell cmd){std_out = CreatePipe}
    out <- hGetContents hout
    code <- waitForProcess ph
    let exitCode = case code of
            ExitSuccess   -> 0
            ExitFailure n -> n
    return (exitCode, out)

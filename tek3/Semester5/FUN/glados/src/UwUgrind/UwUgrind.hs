{-
-- EPITECH PROJECT, 2025
-- GLaDOS
-- File description:
-- UwUgrind - Memory debugging tool for UwU language
-}

module UwUgrind.UwUgrind (
    runWithUwUgrind,
    runProgram,
    runProgramWithState,
    UwUgrindResult (..),
    UwUgrindReport (..),
    UwUgrindOptions (..),
    defaultOptions,
    formatReport,
    formatReportVerbose,
    formatReportShort,
    formatEvents,
    MemoryEvent (..),
    AllocationInfo (..),
    UwUgrindState (..),
    trackAlloc,
    trackFree,
    trackRead,
    trackWrite,
    trackError,
    initState,
) where

import           AST               (Function (..), Param (..), Stmt (..))
import           Compiler.Compiler (compileStmtVM)
import           Data.List         (isInfixOf)
import qualified Data.Map          as Map
import           Parser            (ParseError, parseWithImportsAndCallFilename)
import           UwUgrind.Report   (formatEvents, formatReport,
                                    formatReportShort, formatReportVerbose)
import           UwUgrind.Runner   (UwUgrindResult (..), getUwUgrindState,
                                    runWithUwUgrind)
import           UwUgrind.Tracker  (initState, trackAlloc, trackError,
                                    trackFree, trackRead, trackWrite)
import           UwUgrind.Types    (AllocationInfo (..), MemoryEvent (..),
                                    UwUgrindOptions (..), UwUgrindReport (..),
                                    UwUgrindState (..), defaultOptions)
import           VM.Builtins       (withBuiltins)
import           VM.Type           (Environment, Instruction (..), Value (..))

runProgram :: String -> String -> Either (Either ParseError String) UwUgrindResult
runProgram filename source =
    case parseWithImportsAndCallFilename filename source of
        Left parseErr -> Left (Left parseErr)
        Right (_imports, functions, stmts) -> do
            let env = buildEnvironment functions source
            let compiled = compileWithDebug source stmts
            Right $ runWithUwUgrind (withBuiltins env) [] compiled
  where
    buildEnvironment :: [Function] -> String -> Environment
    buildEnvironment funcs src =
        Map.fromList [(fName f, compileFunctionVMWithDebug src f) | f <- funcs]

runProgramWithState :: String -> String -> Either (Either ParseError String) (UwUgrindResult, UwUgrindState)
runProgramWithState filename source =
    case parseWithImportsAndCallFilename filename source of
        Left parseErr -> Left (Left parseErr)
        Right (_imports, functions, stmts) -> do
            let env = buildEnvironment functions source
            let compiled = compileWithDebug source stmts
            let result = runWithUwUgrind (withBuiltins env) [] compiled
            Right (result, getUwUgrindState result)
  where
    buildEnvironment :: [Function] -> String -> Environment
    buildEnvironment funcs src =
        Map.fromList [(fName f, compileFunctionVMWithDebug src f) | f <- funcs]

compileWithDebug :: String -> [Stmt] -> [Instruction]
compileWithDebug source stmts =
    let sourceLines = zip [1 ..] (lines source)
        memOpLines = findMemoryOpLines sourceLines
     in insertDebugLocs memOpLines $ concatMap compileStmtVM stmts

compileFunctionVMWithDebug :: String -> Function -> Value
compileFunctionVMWithDebug source func =
    let body = fBody func
        paramNames = map paramName (fParams func)
        sourceLines = zip [1 ..] (lines source)
        memOpLines = findMemoryOpLines sourceLines
        compiledBody = insertDebugLocs memOpLines $ concatMap compileStmtVM body
        finalBody =
            if null compiledBody
                then [IPush VNothing, IRet]
                else case last compiledBody of
                    IRet -> compiledBody
                    _    -> compiledBody ++ [IPush VNothing, IRet]
     in VFunc paramNames finalBody

-- | Find lines containing memory operations (mawwoc, fwee)
findMemoryOpLines :: [(Int, String)] -> [(Int, MemOpType)]
findMemoryOpLines = concatMap findOpsInLine
  where
    findOpsInLine (line, content) =
        [(line, MallocOp) | "mawwoc" `isInfixOf` content]
            ++ [(line, FreeOp) | "fwee" `isInfixOf` content]

data MemOpType = MallocOp | FreeOp deriving (Eq, Show)

-- | Insert IDebugLoc instructions before memory operations
insertDebugLocs :: [(Int, MemOpType)] -> [Instruction] -> [Instruction]
insertDebugLocs memOpLines =
    go
        (filter ((== MallocOp) . snd) memOpLines)
        (filter ((== FreeOp) . snd) memOpLines)
  where
    go _ _ [] = []
    go mallocLines freeLines (inst : rest) = case inst of
        IMalloc -> case mallocLines of
            ((line, _) : remaining) -> IDebugLoc line : inst : go remaining freeLines rest
            [] -> inst : go [] freeLines rest
        IFree -> case freeLines of
            ((line, _) : remaining) -> IDebugLoc line : inst : go mallocLines remaining rest
            [] -> inst : go mallocLines [] rest
        _ -> inst : go mallocLines freeLines rest

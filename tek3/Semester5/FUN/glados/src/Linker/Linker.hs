{-
-- EPITECH PROJECT, 2025
-- GLaDOS
-- File description:
-- Linker - Multi-file linking for bytecode programs
-}

module Linker.Linker (
    LinkError (..),
    linkPrograms,
    linkBytecodePrograms,
    linkWithImports,
    mergeEnvironments,
    validateMainEntry,
) where

import           Binary.Types    (BinaryImport (..))
import qualified Data.Map.Strict as Map
import           Data.Maybe      (mapMaybe)
import           System.FilePath (takeBaseName)
import           VM.Type         (Environment, Instruction (..), Value (..))

data LinkError
    = NoMainFunction
    | DuplicateFunction String String String
    | EmptyProgram
    | UnresolvedImport String String -- function name, requesting file
    deriving (Eq)

instance Show LinkError where
    show NoMainFunction = "Link error: No 'main' function defined"
    show (DuplicateFunction name file1 file2) =
        "Link error: Function '" ++ name ++ "' defined in both " ++ file1 ++ " and " ++ file2
    show EmptyProgram = "Link error: No source files provided"
    show (UnresolvedImport name file) =
        "Link error: Unresolved import '" ++ name ++ "' in " ++ file

type CompiledUnit = (FilePath, Environment, [Instruction])

linkPrograms :: [CompiledUnit] -> Either LinkError (Environment, [Instruction])
linkPrograms [] = Left EmptyProgram
linkPrograms units = do
    env <- mergeEnvironments units
    _ <- validateMainEntry env
    let mainInsts = generateMainCall
    return (env, mainInsts)

mergeEnvironments :: [CompiledUnit] -> Either LinkError Environment
mergeEnvironments = foldl mergeEnv (Right Map.empty)
  where
    mergeEnv :: Either LinkError Environment -> CompiledUnit -> Either LinkError Environment
    mergeEnv (Left err) _ = Left err
    mergeEnv (Right acc) (file, env, _) =
        foldl (insertWithCheck file) (Right acc) (Map.toList env)

    insertWithCheck :: FilePath -> Either LinkError Environment -> (String, Value) -> Either LinkError Environment
    insertWithCheck _ (Left err) _ = Left err
    insertWithCheck file (Right acc) (name, val) =
        case Map.lookup name acc of
            Just _  -> Left $ DuplicateFunction name "<previous>" file
            Nothing -> Right $ Map.insert name val acc

validateMainEntry :: Environment -> Either LinkError Value
validateMainEntry env =
    case Map.lookup "main" env of
        Nothing       -> Left NoMainFunction
        Just mainFunc -> Right mainFunc

generateMainCall :: [Instruction]
generateMainCall = [ICallFunc "main"]

type BytecodeProgramUnit = (FilePath, Environment, [Instruction])

linkBytecodePrograms :: [BytecodeProgramUnit] -> Either LinkError (Environment, [Instruction])
linkBytecodePrograms [] = Left EmptyProgram
linkBytecodePrograms units = do
    env <- mergeBytecodeEnvironments units
    _ <- validateMainEntry env
    let mainInsts = generateMainCall
    return (env, mainInsts)

mergeBytecodeEnvironments :: [BytecodeProgramUnit] -> Either LinkError Environment
mergeBytecodeEnvironments = foldl mergeEnv (Right Map.empty)
  where
    mergeEnv :: Either LinkError Environment -> BytecodeProgramUnit -> Either LinkError Environment
    mergeEnv (Left err) _ = Left err
    mergeEnv (Right acc) (file, env, _) =
        foldl (insertWithCheck file) (Right acc) (Map.toList env)

    insertWithCheck :: FilePath -> Either LinkError Environment -> (String, Value) -> Either LinkError Environment
    insertWithCheck _ (Left err) _ = Left err
    insertWithCheck file (Right acc) (name, val) =
        case Map.lookup name acc of
            Just _  -> Left $ DuplicateFunction name "<previous>" file
            Nothing -> Right $ Map.insert name val acc

-- | Extended bytecode unit with imports
type BytecodeProgramUnitWithImports = (FilePath, Environment, [Instruction], [BinaryImport])

{- | Link bytecode programs respecting import declarations
Only imports explicitly declared functions from other files
-}
linkWithImports :: [BytecodeProgramUnitWithImports] -> Either LinkError (Environment, [Instruction])
linkWithImports [] = Left EmptyProgram
linkWithImports units = do
    -- Build a map of all available functions by source file
    let allFuncs = buildFunctionMap units
    -- Resolve imports and build final environment
    env <- resolveAllImports units allFuncs
    _ <- validateMainEntry env
    let mainInsts = generateMainCall
    return (env, mainInsts)

-- | Map from file base name to its exported functions
type FunctionMap = Map.Map String Environment

-- | Build a map of file -> functions
buildFunctionMap :: [BytecodeProgramUnitWithImports] -> FunctionMap
buildFunctionMap = foldr addUnit Map.empty
  where
    addUnit (path, env, _, _) = Map.insert (takeBaseName path) env

-- | Resolve all imports for all units
resolveAllImports :: [BytecodeProgramUnitWithImports] -> FunctionMap -> Either LinkError Environment
resolveAllImports units funcMap = foldl (resolveUnit funcMap) (Right Map.empty) units

-- | Resolve imports for a single unit
resolveUnit :: FunctionMap -> Either LinkError Environment -> BytecodeProgramUnitWithImports -> Either LinkError Environment
resolveUnit _ (Left err) _ = Left err
resolveUnit funcMap (Right acc) (path, ownFuncs, _, imports) = do
    -- Add own functions
    acc' <- foldl (addFunc path) (Right acc) (Map.toList ownFuncs)
    -- Resolve imports
    foldl (resolveImport path funcMap) (Right acc') imports

-- | Add a function, checking for duplicates
addFunc :: FilePath -> Either LinkError Environment -> (String, Value) -> Either LinkError Environment
addFunc _ (Left err) _ = Left err
addFunc file (Right acc) (name, val) =
    case Map.lookup name acc of
        Just _  -> Left $ DuplicateFunction name "<previous>" file
        Nothing -> Right $ Map.insert name val acc

-- | Add a function from import (skip if already exists, no error)
addImportedFunc :: Either LinkError Environment -> (String, Value) -> Either LinkError Environment
addImportedFunc (Left err) _ = Left err
addImportedFunc (Right acc) (name, val) =
    case Map.lookup name acc of
        Just _  -> Right acc -- Already exists, skip (no error for imports)
        Nothing -> Right $ Map.insert name val acc

-- | Resolve a single import declaration
resolveImport :: FilePath -> FunctionMap -> Either LinkError Environment -> BinaryImport -> Either LinkError Environment
resolveImport _ _ (Left err) _ = Left err
resolveImport requestingFile funcMap (Right acc) (BISpecific names sourcePath) =
    let sourceBase = takeBaseName sourcePath
        sourceEnv = Map.findWithDefault Map.empty sourceBase funcMap
        funcsToImport = mapMaybe (\n -> fmap (\v -> (n, v)) (Map.lookup n sourceEnv)) names
        -- Check for missing functions
        missing = filter (`Map.notMember` sourceEnv) names
     in case missing of
            (m : _) -> Left $ UnresolvedImport m requestingFile
            []      -> foldl addImportedFunc (Right acc) funcsToImport
resolveImport _ funcMap (Right acc) (BIAll sourcePath) =
    let sourceBase = takeBaseName sourcePath
        sourceEnv = Map.findWithDefault Map.empty sourceBase funcMap
     in foldl addImportedFunc (Right acc) (Map.toList sourceEnv)

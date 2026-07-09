{-
-- EPITECH PROJECT, 2025
-- GLaDOS
-- File description:
-- Compiler Types
-}

module Compiler.Types (
    CompileEnv (..),
    CompileError (..),
    CompileResult,
    VarInfo (..),
    FuncInfo (..),
    emptyEnv,
    lookupVar,
    defineVar,
    defineFunc,
    lookupFunc,
    enterScope,
    exitScope,
) where

import qualified Data.Map.Strict as M
import           VM.Type         (Insts)

data CompileError
    = UndefinedVariable String
    | UndefinedFunction String
    | TypeMismatch String String
    | InvalidOperation String
    | CompileError String
    deriving (Eq, Show)

type CompileResult a = Either CompileError a

data VarInfo
    = LocalVar Int
    | ArgVar Int
    deriving (Eq, Show)

data FuncInfo = FuncInfo
    { funcInsts :: Insts
    , funcArity :: Int
    }
    deriving (Eq, Show)

data CompileEnv = CompileEnv
    { envVars      :: [M.Map String VarInfo]
    , envFuncs     :: M.Map String FuncInfo
    , envNextLocal :: Int
    }
    deriving (Eq, Show)

emptyEnv :: CompileEnv
emptyEnv =
    CompileEnv
        { envVars = [M.empty]
        , envFuncs = M.empty
        , envNextLocal = 0
        }

lookupVar :: String -> CompileEnv -> Maybe VarInfo
lookupVar name env = go (envVars env)
  where
    go [] = Nothing
    go (scope : rest) =
        case M.lookup name scope of
            Just info -> Just info
            Nothing   -> go rest

defineVar :: String -> VarInfo -> CompileEnv -> CompileEnv
defineVar name info env =
    case envVars env of
        []       -> env{envVars = [M.singleton name info]}
        (s : ss) -> env{envVars = M.insert name info s : ss}

defineFunc :: String -> Insts -> Int -> CompileEnv -> CompileEnv
defineFunc name insts arity env =
    env{envFuncs = M.insert name (FuncInfo insts arity) (envFuncs env)}

lookupFunc :: String -> CompileEnv -> Maybe FuncInfo
lookupFunc name env = M.lookup name (envFuncs env)

enterScope :: CompileEnv -> CompileEnv
enterScope env = env{envVars = M.empty : envVars env}

exitScope :: CompileEnv -> CompileEnv
exitScope env =
    case envVars env of
        []       -> env
        [_]      -> env -- Keep at least one scope
        (_ : ss) -> env{envVars = ss}

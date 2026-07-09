{-# LANGUAGE BangPatterns #-}

{-
-- EPITECH PROJECT, 2025
-- bsglodas
-- File description:
-- Integration - connects Parser to VM
-}

module VM.Integration (runProgram, runProgramWithArgs) where

import           AST               (Function (..))
import           Compiler.Compiler (compileFunctionVM, compileStmtVM)
import qualified Data.Map          as Map
import           Parser            (ParseError, parseWithImportsAndCallFilename)
import           Util.String       (mkRuntimeString)
import           VM.Builtins       (withBuiltins, withBuiltinsAndArgs)
import           VM.Exec           (execWithEnv)
import           VM.Type           (Environment, Value (..))

-- | Run a complete program from source code
runProgram :: String -> String -> Either (Either ParseError String) ([Value], Value)
runProgram filename source =
    let strictFilename = forceStrict filename
     in case parseWithImportsAndCallFilename strictFilename source of
            Left parseErr ->
                Left (Left (forceStrict parseErr))
            Right (_imports, functions, stmts) -> do
                let env = buildEnvironment functions
                let compiled = concatMap compileStmtVM stmts
                let emptyArgs = forceStrict ([] :: [Value])
                case execWithEnv (withBuiltins env) emptyArgs compiled [] of
                    Left err -> Left (Right $ "In file " ++ filename ++ "\nError: " ++ err)
                    Right (val, _, outputs) -> Right (outputs, val)
  where
    buildEnvironment :: [Function] -> Environment
    buildEnvironment funcs =
        Map.fromList [(fName f, compileFunctionVM f) | f <- funcs]

runProgramWithArgs :: String -> String -> [String] -> Either (Either ParseError String) ([Value], Value)
runProgramWithArgs filename source progArgs =
    let strictFilename = forceStrict filename
     in case parseWithImportsAndCallFilename strictFilename source of
            Left parseErr ->
                Left (Left (forceStrict parseErr))
            Right (_imports, functions, stmts) -> do
                let env = buildEnvironment functions
                let compiled = concatMap compileStmtVM stmts
                let argValues = forceStrict (map VString (map mkRuntimeString progArgs))
                case execWithEnv (withBuiltinsAndArgs env argValues) argValues compiled [] of
                    Left err -> Left (Right $ "In file " ++ filename ++ "\nError: " ++ err)
                    Right (val, _, outputs) -> Right (outputs, val)
  where
    buildEnvironment :: [Function] -> Environment
    buildEnvironment funcs =
        Map.fromList [(fName f, compileFunctionVM f) | f <- funcs]

forceStrict :: a -> a
forceStrict x = x `seq` x

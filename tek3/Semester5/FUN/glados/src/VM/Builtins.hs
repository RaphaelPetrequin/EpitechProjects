{-
-- EPITECH PROJECT, 2025
-- GLaDOS
-- File description:
-- Built-in functions exposed to user programs
-}

module VM.Builtins (
    builtinEnv,
    withBuiltins,
    withBuiltinsAndArgs,
) where

import qualified Data.Map.Strict as Map
import           Util.List       (mkRuntimeList)
import           VM.Type         (Instruction (..), Value (..))

builtinLen :: Value
builtinLen =
    VFunc
        ["value"]
        [ IPushVar "value"
        , IGetLen
        , IRet
        ]

builtinEnv :: Map.Map String Value
builtinEnv = Map.fromList [("len", builtinLen)]

withBuiltins :: Map.Map String Value -> Map.Map String Value
withBuiltins env = Map.union env builtinEnv

withBuiltinsAndArgs :: Map.Map String Value -> [Value] -> Map.Map String Value
withBuiltinsAndArgs env args =
    let argc = VInt (length args)
        argv = VList (mkRuntimeList args)
        argEnv = Map.fromList [("argc", argc), ("argv", argv)]
     in Map.unions [argEnv, env, builtinEnv]

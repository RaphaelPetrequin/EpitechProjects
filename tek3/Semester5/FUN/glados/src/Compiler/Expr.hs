{-
-- EPITECH PROJECT, 2025
-- GLaDOS
-- File description:
-- Compiler Expr
-}

module Compiler.Expr (
    compileExpr,
) where

import           AST            (Expr (..), UnaryOp (..))
import           Compiler.Types (CompileEnv (..), CompileError (..),
                                 CompileResult, VarInfo (..), lookupVar)
import           VM.Type        (Instruction (..), Operator (..), Value (..))

compileExpr :: CompileEnv -> Expr -> CompileResult [Instruction]
compileExpr env expr = case expr of
    EInt n -> Right [IPush (VInt n)]
    EBool b -> Right [IPush (VBool b)]
    EFloat f -> Right [IPush (VInt (truncate f))]
    EChar c -> Right [IPush (VInt (fromEnum c))]
    EString [] -> Right [IPush (VInt 0)]
    EString (c : _) -> Right [IPush (VInt (fromEnum c))]
    EStringInterp _ ->
        Left $ CompileError "String interpolation is not supported in this compiler mode"
    EVar name ->
        case lookupVar name env of
            Just (ArgVar idx) -> Right [IPushArg idx]
            Just (LocalVar _) ->
                Left $
                    CompileError $
                        "Local variable access not yet implemented: " ++ name
            Nothing -> Left $ UndefinedVariable name
    EBinOp op left right -> do
        rightCode <- compileExpr env right
        leftCode <- compileExpr env left
        Right $ rightCode ++ leftCode ++ [IPush (VOp op), ICall]
    EUnaryOp uop operand -> compileUnaryOp env uop operand
    ECall name args -> compileCall env name args
    EList exprs -> compileList env exprs
    EIndex target idx -> do
        targetCode <- compileExpr env target
        indexCode <- compileExpr env idx
        Right $ targetCode ++ indexCode ++ [IIndex]
    EMalloc sizeExpr -> do
        sizeCode <- compileExpr env sizeExpr
        Right $ sizeCode ++ [IMalloc]
    EMemRead ptrExpr offsetExpr -> do
        ptrCode <- compileExpr env ptrExpr
        offsetCode <- compileExpr env offsetExpr
        Right $ ptrCode ++ offsetCode ++ [IMemRead]
    EMemSize ptrExpr -> do
        ptrCode <- compileExpr env ptrExpr
        Right $ ptrCode ++ [IMemSize]

compileUnaryOp :: CompileEnv -> UnaryOp -> Expr -> CompileResult [Instruction]
compileUnaryOp env uop operand = do
    operandCode <- compileExpr env operand
    case uop of
        UNeg -> Right $ [IPush (VInt 0)] ++ operandCode ++ [IPush (VOp OSub), ICall]
        UNot -> Right $ operandCode ++ [IPush (VOp ONot), ICall]
        UPostInc _ -> Left $ CompileError "Post-increment not yet supported"
        UPostDec _ -> Left $ CompileError "Post-decrement not yet supported"

compileCall :: CompileEnv -> String -> [Expr] -> CompileResult [Instruction]
compileCall env name args = do
    _argsCode <- concat <$> mapM (compileExpr env) (reverse args)
    Left $ UndefinedFunction name

compileList :: CompileEnv -> [Expr] -> CompileResult [Instruction]
compileList env exprs = do
    elemsCode <- concat <$> mapM (compileExpr env) exprs
    Right $ elemsCode ++ [IBuildList (length exprs)]

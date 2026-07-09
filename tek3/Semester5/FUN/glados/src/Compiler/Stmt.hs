{-
-- EPITECH PROJECT, 2025
-- GLaDOS
-- File description:
-- Compiler Stmt
-}

module Compiler.Stmt (
    compileStmt,
    compileStmts,
) where

import           AST            (CompoundOp (..), Expr (..), Operator (..),
                                 Stmt (..), Type (..))
import           Compiler.Expr  (compileExpr)
import           Compiler.Types (CompileEnv (..), CompileError (..),
                                 CompileResult, VarInfo (..), defineVar,
                                 enterScope, exitScope)
import           VM.Type        (Instruction (..), Value (..))

compileStmts :: CompileEnv -> [Stmt] -> CompileResult ([Instruction], CompileEnv)
compileStmts env [] = Right ([], env)
compileStmts env (stmt : rest) = do
    (stmtCode, env') <- compileStmt env stmt
    (restCode, env'') <- compileStmts env' rest
    Right (stmtCode ++ restCode, env'')

compileStmt :: CompileEnv -> Stmt -> CompileResult ([Instruction], CompileEnv)
compileStmt env stmt = case stmt of
    SExpr expr -> do
        code <- compileExpr env expr
        Right (code, env)
    SPush expr -> do
        code <- compileExpr env expr
        Right (code, env)
    SAssign _ty name expr -> do
        code <- compileExpr env expr
        let idx = envNextLocal env
        let env' = defineVar name (LocalVar idx) env
        let env'' = env'{envNextLocal = idx + 1}
        Right (code, env'')
    SCompoundAssign cop name expr -> do
        let op = compoundOpToOperator cop
        let binExpr = EBinOp op (EVar name) expr
        compileStmt env (SAssign TInt name binExpr)
    SIf cond thenStmts elseIfs mElse -> do
        compileIf env cond thenStmts elseIfs mElse
    SLoopFor var start end body -> do
        compileForLoop env var start end body
    SLoopForEach{} ->
        Left $ CompileError "for-each loops are not supported in this compiler mode yet"
    SLoopWhile cond body -> do
        compileWhileLoop env cond body
    SShow expr -> do
        code <- compileExpr env expr
        Right (code ++ [IPrint], env)
    SStop -> Right ([IRet], env)
    SSkip -> Left $ CompileError "Skip (continue) not yet supported"
    SFree ptrExpr -> do
        ptrCode <- compileExpr env ptrExpr
        Right (ptrCode ++ [IFree], env)
    SMemWrite ptrExpr offsetExpr valExpr -> do
        ptrCode <- compileExpr env ptrExpr
        offsetCode <- compileExpr env offsetExpr
        valCode <- compileExpr env valExpr
        Right (ptrCode ++ offsetCode ++ valCode ++ [IMemWrite], env)

compoundOpToOperator :: CompoundOp -> Operator
compoundOpToOperator cop = case cop of
    OpPlusEq  -> OAdd
    OpMinusEq -> OSub
    OpMulEq   -> OMul
    OpDivEq   -> ODiv
    OpModEq   -> OMod

compileIf ::
    CompileEnv ->
    Expr ->
    [Stmt] ->
    [(Expr, [Stmt])] ->
    Maybe [Stmt] ->
    CompileResult ([Instruction], CompileEnv)
compileIf env cond thenStmts elseIfs mElse = do
    condCode <- compileExpr env cond
    let env' = enterScope env
    (thenCode, _) <- compileStmts env' thenStmts
    let env'' = exitScope env'
    case (elseIfs, mElse) of
        ([], Nothing) ->
            let jumpLen = length thenCode
             in Right (condCode ++ [IJumpIfFalse jumpLen] ++ thenCode, env'')
        ([], Just elseStmts) -> do
            (elseCode, _) <- compileStmts (enterScope env'') elseStmts
            let thenJump = length elseCode
            let elseJump = length thenCode + 1
            Right
                ( condCode
                    ++ [IJumpIfFalse elseJump]
                    ++ thenCode
                    ++ [IJumpIfFalse thenJump]
                    ++ elseCode
                , env''
                )
        ((elifCond, elifBody) : restElifs, _) -> do
            let elifStmt = SIf elifCond elifBody restElifs mElse
            (elifCode, env''') <- compileStmt env'' elifStmt
            let thenJumpLen = length elifCode
            let condJumpLen = length thenCode + 1 + length [IJumpIfFalse 0]
            Right
                ( condCode
                    ++ [IJumpIfFalse condJumpLen]
                    ++ thenCode
                    ++ [IPush (VBool False), IJumpIfFalse thenJumpLen]
                    ++ elifCode
                , env'''
                )

compileForLoop ::
    CompileEnv ->
    String ->
    Expr ->
    Expr ->
    [Stmt] ->
    CompileResult ([Instruction], CompileEnv)
compileForLoop env var start end body = do
    startCode <- compileExpr env start
    let env' = enterScope env
    let idx = envNextLocal env'
    let env'' = defineVar var (ArgVar idx) env'
    (bodyCode, _) <- compileStmts env'' body
    _ <- compileExpr env'' end
    Right (startCode ++ bodyCode, exitScope env'')

compileWhileLoop ::
    CompileEnv ->
    Expr ->
    [Stmt] ->
    CompileResult ([Instruction], CompileEnv)
compileWhileLoop env cond body = do
    condCode <- compileExpr env cond
    let env' = enterScope env
    (bodyCode, _) <- compileStmts env' body
    let env'' = exitScope env'
    let bodyLen = length bodyCode
    Right
        ( condCode
            ++ [IJumpIfFalse (bodyLen + 1)]
            ++ bodyCode
        , env''
        )

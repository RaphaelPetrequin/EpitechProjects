{-
-- EPITECH PROJECT, 2025
-- GLaDOS
-- File description:
-- Compiler - All compiler functionality in one module
-}

module Compiler.Compiler (
    -- VM Compiler (direct AST to instructions)
    compileExprVM,
    compileStmtVM,
    compileFunctionVM,
    astOpToVMOp,
    compoundOpToOperator,
    -- Scope management (private but testable)
    _enterScope,
    _exitScope,
    _lookupFunc,
    getFuncInsts,
    getFuncArity,
    -- Higher-level Compiler (with CompileEnv)
    compile,
    compileFunction,
    compileProgram,
    CompileEnv (..),
    CompileError (..),
    CompileResult,
    VarInfo (..),
    emptyEnv,
    defineVar,
    defineFunc,
) where

import           AST
import           Data.List       (foldl')
import qualified Data.Map.Strict as M
import           Util.String     (mkRuntimeString)
import           VM.Type

-- ============================================================================
-- COMPILER TYPES
-- ============================================================================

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
emptyEnv = CompileEnv [M.empty] M.empty 0

lookupVar :: String -> CompileEnv -> Maybe VarInfo
lookupVar name env = go (envVars env)
  where
    go [] = Nothing
    go (scope : scopes) = case M.lookup name scope of
        Just info -> Just info
        Nothing   -> go scopes

defineVar :: String -> VarInfo -> CompileEnv -> CompileEnv
defineVar name info env =
    case envVars env of
        []       -> env{envVars = [M.singleton name info]}
        (s : ss) -> env{envVars = M.insert name info s : ss}

defineFunc :: String -> Insts -> Int -> CompileEnv -> CompileEnv
defineFunc name insts arity env =
    env{envFuncs = M.insert name (FuncInfo insts arity) (envFuncs env)}

_lookupFunc :: String -> CompileEnv -> Maybe FuncInfo
_lookupFunc name env = M.lookup name (envFuncs env)

getFuncInsts :: String -> CompileEnv -> Maybe [Instruction]
getFuncInsts name env = funcInsts <$> _lookupFunc name env

getFuncArity :: String -> CompileEnv -> Maybe Int
getFuncArity name env = funcArity <$> _lookupFunc name env

_enterScope :: CompileEnv -> CompileEnv
_enterScope env = env{envVars = M.empty : envVars env, envNextLocal = 0}

_exitScope :: CompileEnv -> CompileEnv
_exitScope env =
    case envVars env of
        []       -> env
        (_ : ss) -> env{envVars = ss}

-- ============================================================================
-- HIGHER-LEVEL COMPILER (with CompileEnv)
-- ============================================================================

compile :: Expr -> CompileResult [Instruction]
compile = compileExprHL emptyEnv

compileExprHL :: CompileEnv -> Expr -> CompileResult [Instruction]
compileExprHL env expr = case expr of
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
        rightCode <- compileExprHL env right
        leftCode <- compileExprHL env left
        Right $ rightCode ++ leftCode ++ [IPush (VOp op), ICall]
    EUnaryOp uop operand -> compileUnaryOpHL env uop operand
    ECall name args -> compileCallHL env name args
    EIndex target idx -> do
        targetCode <- compileExprHL env target
        indexCode <- compileExprHL env idx
        Right $ targetCode ++ indexCode ++ [IIndex]
    EList exprs -> do
        elemsCode <- concat <$> mapM (compileExprHL env) exprs
        Right $ elemsCode ++ [IBuildList (length exprs)]
    EMalloc sizeExpr -> do
        sizeCode <- compileExprHL env sizeExpr
        Right $ sizeCode ++ [IMalloc]
    EMemRead ptrExpr offsetExpr -> do
        ptrCode <- compileExprHL env ptrExpr
        offsetCode <- compileExprHL env offsetExpr
        Right $ ptrCode ++ offsetCode ++ [IMemRead]
    EMemSize ptrExpr -> do
        ptrCode <- compileExprHL env ptrExpr
        Right $ ptrCode ++ [IMemSize]

compileUnaryOpHL :: CompileEnv -> UnaryOp -> Expr -> CompileResult [Instruction]
compileUnaryOpHL env uop operand = do
    operandCode <- compileExprHL env operand
    case uop of
        UNeg -> Right $ [IPush (VInt 0)] ++ operandCode ++ [IPush (VOp OSub), ICall]
        UNot -> Right $ operandCode ++ [IPush (VOp ONot), ICall]
        UPostInc _ -> Left $ CompileError "Post-increment not yet supported"
        UPostDec _ -> Left $ CompileError "Post-decrement not yet supported"

compileCallHL :: CompileEnv -> String -> [Expr] -> CompileResult [Instruction]
compileCallHL env name args = do
    _argsCode <- concat <$> mapM (compileExprHL env) (reverse args)
    Left $ UndefinedFunction name

compileStmtHL :: CompileEnv -> Stmt -> CompileResult ([Instruction], CompileEnv)
compileStmtHL env stmt = case stmt of
    SExpr expr -> do
        code <- compileExprHL env expr
        Right (code, env)
    SPush expr -> do
        code <- compileExprHL env expr
        Right (code, env)
    SAssign _ty name expr -> do
        code <- compileExprHL env expr
        let idx = envNextLocal env
        let env' = defineVar name (LocalVar idx) env
        let env'' = env'{envNextLocal = idx + 1}
        Right (code, env'')
    SCompoundAssign cop name expr -> do
        let op = compoundOpToOperator cop
        let binExpr = EBinOp op (EVar name) expr
        compileStmtHL env (SAssign TInt name binExpr)
    SIf cond thenStmts elseIfs mElse -> do
        compileIfHL env cond thenStmts elseIfs mElse
    SLoopFor var start end body -> do
        compileForLoopHL env var start end body
    SLoopForEach{} ->
        Left $ CompileError "for-each loops are not supported in this compiler mode"
    SLoopWhile cond body -> do
        compileWhileLoopHL env cond body
    SShow expr -> do
        code <- compileExprHL env expr
        Right (code ++ [IPrint], env)
    SStop -> Right ([IRet], env)
    SSkip -> Left $ CompileError "Skip (continue) not yet supported"
    SFree ptrExpr -> do
        ptrCode <- compileExprHL env ptrExpr
        Right (ptrCode ++ [IFree], env)
    SMemWrite ptrExpr offsetExpr valExpr -> do
        ptrCode <- compileExprHL env ptrExpr
        offsetCode <- compileExprHL env offsetExpr
        valCode <- compileExprHL env valExpr
        Right (ptrCode ++ offsetCode ++ valCode ++ [IMemWrite], env)

compoundOpToOperator :: CompoundOp -> Operator
compoundOpToOperator cop = case cop of
    OpPlusEq  -> OAdd
    OpMinusEq -> OSub
    OpMulEq   -> OMul
    OpDivEq   -> ODiv
    OpModEq   -> OMod

compileStmtsHL :: CompileEnv -> [Stmt] -> CompileResult ([Instruction], CompileEnv)
compileStmtsHL env [] = Right ([], env)
compileStmtsHL env (stmt : rest) = do
    (stmtCode, env') <- compileStmtHL env stmt
    (restCode, env'') <- compileStmtsHL env' rest
    Right (stmtCode ++ restCode, env'')

compileIfHL ::
    CompileEnv ->
    Expr ->
    [Stmt] ->
    [(Expr, [Stmt])] ->
    Maybe [Stmt] ->
    CompileResult ([Instruction], CompileEnv)
compileIfHL env cond thenStmts elseIfs mElse = do
    condCode <- compileExprHL env cond
    (thenCode, _env1) <- compileStmtsHL env thenStmts
    (elseCode, env2) <- compileElseIfHL env elseIfs mElse
    let code =
            condCode
                ++ [IJumpIfFalse (length thenCode + 1)]
                ++ thenCode
                ++ [IJump (length elseCode)]
                ++ elseCode
    Right (code, env2)
  where
    compileElseIfHL ::
        CompileEnv ->
        [(Expr, [Stmt])] ->
        Maybe [Stmt] ->
        CompileResult ([Instruction], CompileEnv)
    compileElseIfHL env' [] (Just elseStmts) = compileStmtsHL env' elseStmts
    compileElseIfHL env' [] Nothing = Right ([], env')
    compileElseIfHL env' ((elifCond, elifStmts) : rest) mElseStmts = do
        elifCondCode <- compileExprHL env' elifCond
        (elifCode, env'') <- compileStmtsHL env' elifStmts
        (restCode, env''') <- compileElseIfHL env'' rest mElseStmts
        let code =
                elifCondCode
                    ++ [IJumpIfFalse (length elifCode + 1)]
                    ++ elifCode
                    ++ [IJump (length restCode)]
                    ++ restCode
        Right (code, env''')

compileForLoopHL ::
    CompileEnv ->
    String ->
    Expr ->
    Expr ->
    [Stmt] ->
    CompileResult ([Instruction], CompileEnv)
compileForLoopHL env var startExpr endExpr body = do
    startCode <- compileExprHL env startExpr
    endCode <- compileExprHL env endExpr
    let env' = defineVar var (LocalVar (envNextLocal env)) env
    let env'' = env'{envNextLocal = envNextLocal env' + 1}
    (bodyCode, _) <- compileStmtsHL env'' body
    let code = startCode ++ [ISetVar var] ++ endCode ++ bodyCode
    Right (code, env'')

compileWhileLoopHL ::
    CompileEnv ->
    Expr ->
    [Stmt] ->
    CompileResult ([Instruction], CompileEnv)
compileWhileLoopHL env cond body = do
    condCode <- compileExprHL env cond
    (bodyCode, env') <- compileStmtsHL env body
    let code = condCode ++ [IJumpIfFalse (length bodyCode + 1)] ++ bodyCode ++ [IJump (-(length bodyCode + 1 + length condCode))]
    Right (code, env')

compileFunction :: CompileEnv -> Function -> CompileResult ([Instruction], CompileEnv)
compileFunction env func = do
    let params = fParams func
    let paramEnv = foldr addParam env (zip [0 ..] params)
    (bodyCode, _) <- compileStmtsHL paramEnv (fBody func)
    let code = bodyCode ++ ensureReturn bodyCode
    let env' = defineFunc (fName func) code (length params) env
    Right (code, env')
  where
    addParam :: (Int, Param) -> CompileEnv -> CompileEnv
    addParam (idx, param) = defineVar (paramName param) (ArgVar idx)

    ensureReturn :: [Instruction] -> [Instruction]
    ensureReturn insts
        | null insts = [IPush VNothing, IRet]
        | last insts == IRet = []
        | otherwise = [IPush VNothing, IRet]

compileProgram :: [Function] -> CompileResult (CompileEnv, [(String, [Instruction])])
compileProgram funcs = go emptyEnv funcs []
  where
    go ::
        CompileEnv ->
        [Function] ->
        [(String, [Instruction])] ->
        CompileResult (CompileEnv, [(String, [Instruction])])
    go env [] acc = Right (env, reverse acc)
    go env (f : fs) acc = do
        (code, env') <- compileFunction env f
        go env' fs ((fName f, code) : acc)

-- ============================================================================
-- VM COMPILER (direct AST to instructions, no environment)
-- ============================================================================

-- | Compile an expression to instructions
compileExprVM :: Expr -> [Instruction]
compileExprVM (EInt n) = [IPush (VInt n)]
compileExprVM (EFloat f) = [IPush (VFloat (realToFrac f))]
compileExprVM (EBool b) = [IPush (VBool b)]
compileExprVM (EChar c) = [IPush (VChar c)]
compileExprVM (EString s) = [IPush (VString (mkRuntimeString s))]
compileExprVM (EStringInterp parts) = compileStringInterp parts
compileExprVM (EVar name) = [IPushVar name]
compileExprVM (EList exprs) =
    concatMap compileExprVM exprs ++ [IBuildList (length exprs)]
compileExprVM (EIndex target idx) = compileExprVM target ++ compileExprVM idx ++ [IIndex]
compileExprVM (ECall fname args) =
    concatMap compileExprVM args ++ [ICallFunc fname]
compileExprVM (EBinOp op left right) =
    compileExprVM right ++ compileExprVM left ++ [IPush (VOp (astOpToVMOp op)), ICall]
compileExprVM (EUnaryOp UNeg expr) =
    [IPush (VInt (-1))] ++ compileExprVM expr ++ [IPush (VOp OMul), ICall]
compileExprVM (EUnaryOp UNot expr) =
    compileExprVM expr ++ [IPush (VOp ONot), ICall]
compileExprVM (EUnaryOp (UPostInc amt) (EVar name)) =
    compilePostUpdate name amt OAdd
compileExprVM (EUnaryOp (UPostDec amt) (EVar name)) =
    compilePostUpdate name amt OSub
compileExprVM (EUnaryOp _ expr) = compileExprVM expr
compileExprVM (EMalloc sizeExpr) = compileExprVM sizeExpr ++ [IMalloc]
compileExprVM (EMemRead ptrExpr offsetExpr) = compileExprVM ptrExpr ++ compileExprVM offsetExpr ++ [IMemRead]
compileExprVM (EMemSize ptrExpr) = compileExprVM ptrExpr ++ [IMemSize]

compileStringInterp :: [StringPart] -> [Instruction]
compileStringInterp parts =
    case filteredParts of
        [] -> [IPush (VString (mkRuntimeString ""))]
        [single] -> compilePart single
        (part : rest) ->
            compileStringInterp rest
                ++ compilePart part
                ++ [IPush (VOp OAdd), ICall]
  where
    filteredParts = filter (not . isEmptyText) parts

    isEmptyText (SPText "") = True
    isEmptyText _           = False

    compilePart (SPText text) = [IPush (VString (mkRuntimeString text))]
    compilePart (SPExpr expr) = compileExprVM expr ++ [IToString]

data FlowCode = FlowCode
    { fcCode      :: [Instruction]
    , fcBreaks    :: [Int]
    , fcContinues :: [Int]
    }

emptyFlow :: FlowCode
emptyFlow = FlowCode [] [] []

plainFlow :: [Instruction] -> FlowCode
plainFlow instrs = FlowCode instrs [] []

appendFlow :: FlowCode -> FlowCode -> FlowCode
appendFlow (FlowCode code1 breaks1 conts1) (FlowCode code2 breaks2 conts2) =
    let len1 = length code1
     in FlowCode
            (code1 ++ code2)
            (breaks1 ++ map (+ len1) breaks2)
            (conts1 ++ map (+ len1) conts2)

shiftPositions :: [Int] -> Int -> [Int]
shiftPositions positions offset = map (+ offset) positions

compileBlockInLoop :: [Stmt] -> FlowCode
compileBlockInLoop = foldl' appendFlow emptyFlow . map compileStmtInLoop

compileStmtInLoop :: Stmt -> FlowCode
compileStmtInLoop stmt = case stmt of
    SExpr expr -> plainFlow (compileExprVM expr)
    SPush expr -> plainFlow (compileExprVM expr ++ [IRet])
    SAssign _typ varName expr -> plainFlow (compileExprVM expr ++ [ISetVar varName])
    SCompoundAssign op varName expr ->
        let vmOp = case op of
                AST.OpPlusEq  -> OAdd
                AST.OpMinusEq -> OSub
                AST.OpMulEq   -> OMul
                AST.OpDivEq   -> ODiv
                AST.OpModEq   -> OMod
            code = compileExprVM expr ++ [IPushVar varName] ++ [IPush (VOp vmOp), ICall, ISetVar varName]
         in plainFlow code
    SIf cond thenStmts _ elseStmts -> compileIfInLoop cond thenStmts elseStmts
    SLoopFor varName startExpr endExpr body -> plainFlow (compileLoopFor varName startExpr endExpr body)
    SLoopForEach varName collection body -> plainFlow (compileLoopForEach varName collection body)
    SLoopWhile cond body -> plainFlow (compileLoopWhile cond body)
    SShow expr -> plainFlow (compileExprVM expr ++ [IPrint])
    SStop -> FlowCode [IJump 0] [0] []
    SSkip -> FlowCode [IJump 0] [] [0]
    SFree ptrExpr -> plainFlow (compileExprVM ptrExpr ++ [IFree])
    SMemWrite ptrExpr offsetExpr valExpr -> plainFlow (compileExprVM ptrExpr ++ compileExprVM offsetExpr ++ compileExprVM valExpr ++ [IMemWrite])

compileIfInLoop :: Expr -> [Stmt] -> Maybe [Stmt] -> FlowCode
compileIfInLoop cond thenStmts elseStmts =
    let condCode = compileExprVM cond
        thenFlow = compileBlockInLoop thenStmts
        elseFlow = maybe emptyFlow compileBlockInLoop elseStmts
        condLen = length condCode
        thenLen = length (fcCode thenFlow)
        elseLen = length (fcCode elseFlow)
        hasElse = elseLen > 0
        jumpToEnd = if hasElse then [IJump elseLen] else []
        condJumpLen = condLen + 1
        code =
            condCode
                ++ [IJumpIfFalse (thenLen + length jumpToEnd)]
                ++ fcCode thenFlow
                ++ jumpToEnd
                ++ fcCode elseFlow
        breakPositions =
            shiftPositions (fcBreaks thenFlow) condJumpLen
                ++ shiftPositions (fcBreaks elseFlow) (condJumpLen + thenLen + length jumpToEnd)
        continuePositions =
            shiftPositions (fcContinues thenFlow) condJumpLen
                ++ shiftPositions (fcContinues elseFlow) (condJumpLen + thenLen + length jumpToEnd)
     in FlowCode code breakPositions continuePositions

patchJumps :: [Instruction] -> [Int] -> Int -> Int -> [Instruction]
patchJumps code positions baseOffset targetIndex =
    foldl'
        ( \acc pos ->
            let curIndex = baseOffset + pos
                offset = targetIndex - (curIndex + 1)
             in replaceAt pos (IJump offset) acc
        )
        code
        positions

replaceAt :: Int -> Instruction -> [Instruction] -> [Instruction]
replaceAt idx newVal instrs =
    case splitAt idx instrs of
        (before, _ : after) -> before ++ (newVal : after)
        _                   -> error "Invalid jump patch index"

compileLoopWhile :: Expr -> [Stmt] -> [Instruction]
compileLoopWhile cond body =
    let condCode = compileExprVM cond
        bodyFlow = compileBlockInLoop body
        condLen = length condCode
        bodyLen = length (fcCode bodyFlow)
        bodyOffset = condLen + 1
        loopLen = condLen + bodyLen + 2
        patchedBodyContinues = patchJumps (fcCode bodyFlow) (fcContinues bodyFlow) bodyOffset 0
        patchedBody =
            patchJumps
                patchedBodyContinues
                (fcBreaks bodyFlow)
                bodyOffset
                loopLen
     in condCode
            ++ [IJumpIfFalse (bodyLen + 1)]
            ++ patchedBody
            ++ [IJump (-loopLen)]

compileLoopFor :: String -> Expr -> Expr -> [Stmt] -> [Instruction]
compileLoopFor varName startExpr endExpr body =
    let initCode = compileExprVM startExpr ++ [ISetVar varName]
        condCode = compileExprVM endExpr ++ [IPushVar varName] ++ [IPush (VOp OLessEq), ICall]
        bodyFlow = compileBlockInLoop body
        incrCode = [IPushVar varName, IPush (VInt 1), IPush (VOp OAdd), ICall, ISetVar varName]
        initLen = length initCode
        condLen = length condCode
        bodyLen = length (fcCode bodyFlow)
        incrLen = length incrCode
        bodyOffset = initLen + condLen + 1
        loopLen = initLen + condLen + 1 + bodyLen + incrLen + 1
        incrStart = bodyOffset + bodyLen
        patchedBodyContinues = patchJumps (fcCode bodyFlow) (fcContinues bodyFlow) bodyOffset incrStart
        patchedBody =
            patchJumps
                patchedBodyContinues
                (fcBreaks bodyFlow)
                bodyOffset
                loopLen
        backJump = initLen - loopLen
     in initCode
            ++ condCode
            ++ [IJumpIfFalse (bodyLen + incrLen + 1)]
            ++ patchedBody
            ++ incrCode
            ++ [IJump backJump]

compileLoopForEach :: String -> Expr -> [Stmt] -> [Instruction]
compileLoopForEach varName collection body =
    let strVar = "__forin_str_" ++ varName
        idxVar = "__forin_idx_" ++ varName
        lenVar = "__forin_len_" ++ varName
        initCode =
            compileExprVM collection
                ++ [ISetVar strVar]
                ++ [IPush (VInt 0), ISetVar idxVar]
                ++ [IPushVar strVar, IGetLen, ISetVar lenVar]
        iterSetup =
            [ IPushVar strVar
            , IPushVar idxVar
            , IIndex
            , ISetVar varName
            ]
        iterFlow = plainFlow iterSetup
        bodyFlow = compileBlockInLoop body
        fullFlow = appendFlow iterFlow bodyFlow
        bodyCode = fcCode fullFlow
        condCode =
            [ IPushVar lenVar
            , IPushVar idxVar
            , IPush (VOp OLess)
            , ICall
            ]
        incrCode =
            [ IPushVar idxVar
            , IPush (VInt 1)
            , IPush (VOp OAdd)
            , ICall
            , ISetVar idxVar
            ]
        initLen = length initCode
        condLen = length condCode
        bodyLen = length bodyCode
        incrLen = length incrCode
        bodyOffset = initLen + condLen + 1
        loopLen = initLen + condLen + 1 + bodyLen + incrLen + 1
        incrStart = bodyOffset + bodyLen
        patchedBodyContinues = patchJumps bodyCode (fcContinues fullFlow) bodyOffset incrStart
        patchedBody =
            patchJumps
                patchedBodyContinues
                (fcBreaks fullFlow)
                bodyOffset
                loopLen
        backJump = initLen - loopLen
     in initCode
            ++ condCode
            ++ [IJumpIfFalse (bodyLen + incrLen + 1)]
            ++ patchedBody
            ++ incrCode
            ++ [IJump backJump]

-- | Compile a statement to instructions
compileStmtVM :: Stmt -> [Instruction]
compileStmtVM (SExpr expr) = compileExprVM expr
compileStmtVM (SPush expr) = compileExprVM expr ++ [IRet]
compileStmtVM (SAssign _typ varName expr) =
    compileExprVM expr ++ [ISetVar varName]
compileStmtVM (SCompoundAssign op varName expr) =
    let vmOp = case op of
            AST.OpPlusEq  -> OAdd
            AST.OpMinusEq -> OSub
            AST.OpMulEq   -> OMul
            AST.OpDivEq   -> ODiv
            AST.OpModEq   -> OMod
     in compileExprVM expr ++ [IPushVar varName] ++ [IPush (VOp vmOp), ICall, ISetVar varName]
compileStmtVM (SIf cond thenStmts _elseIfChains elseStmts) =
    let condCode = compileExprVM cond
        thenCode = concatMap compileStmtVM thenStmts
        elseCode = case elseStmts of
            Just stmts -> concatMap compileStmtVM stmts
            Nothing    -> []
        skipThenCode = if null elseCode then 0 else length elseCode
        jumpToEnd = [IJump skipThenCode | not (null elseCode)]
     in condCode ++ [IJumpIfFalse (length thenCode + length jumpToEnd)] ++ thenCode ++ jumpToEnd ++ elseCode
compileStmtVM (SLoopFor varName startExpr endExpr body) =
    compileLoopFor varName startExpr endExpr body
compileStmtVM (SLoopForEach varName collection body) =
    compileLoopForEach varName collection body
compileStmtVM (SLoopWhile cond body) =
    compileLoopWhile cond body
compileStmtVM (SShow expr) = compileExprVM expr ++ [IPrint]
compileStmtVM SStop = [IRet]
compileStmtVM SSkip = []
compileStmtVM (SFree ptrExpr) = compileExprVM ptrExpr ++ [IFree]
compileStmtVM (SMemWrite ptrExpr offsetExpr valExpr) = compileExprVM ptrExpr ++ compileExprVM offsetExpr ++ compileExprVM valExpr ++ [IMemWrite]

-- | Compile a function definition
compileFunctionVM :: Function -> Value
compileFunctionVM (Function _fname params _ body) =
    let paramNames = map paramName params
        compiledBody = concatMap compileStmtVM body
        finalBody =
            if null compiledBody
                then [IPush VNothing, IRet]
                else case last compiledBody of
                    IRet -> compiledBody
                    _    -> compiledBody ++ [IPush VNothing, IRet]
     in VFunc paramNames finalBody

-- | Convert AST operator to VM operator
astOpToVMOp :: AST.Operator -> Operator
astOpToVMOp AST.OAdd       = OAdd
astOpToVMOp AST.OSub       = OSub
astOpToVMOp AST.OMul       = OMul
astOpToVMOp AST.ODiv       = ODiv
astOpToVMOp AST.OMod       = OMod
astOpToVMOp AST.OEq        = OEq
astOpToVMOp AST.ONotEq     = ONotEq
astOpToVMOp AST.OLess      = OLess
astOpToVMOp AST.OLessEq    = OLessEq
astOpToVMOp AST.OGreater   = OGreater
astOpToVMOp AST.OGreaterEq = OGreaterEq
astOpToVMOp AST.OAnd       = OAnd
astOpToVMOp AST.OOr        = OOr
astOpToVMOp _              = OAdd -- default

compilePostUpdate :: String -> Int -> Operator -> [Instruction]
compilePostUpdate name amt op =
    [ IPush (VInt amt)
    , IPushVar name
    , IPush (VOp op)
    , ICall
    , ISetVar name
    , IPushVar name
    ]

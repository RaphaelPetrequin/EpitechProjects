{-
-- EPITECH PROJECT, 2025
-- bsglodas
-- File description:
-- AST
-}

module AST (Type (..), Expr (..), Stmt (..), Function (..), UnaryOp (..), CompoundOp (..), Import (..), Param (..), Operator (..), StringPart (..)) where

import           VM.Type (Operator (..))

data Import
    = ImportSpecific [String] FilePath -- bring func1, func2 from file.uwu
    | ImportAll FilePath -- bring * from file.uwu
    deriving (Eq)

data Type
    = TInt
    | TFloat
    | TBool
    | TChar
    | TString
    | TList [Type]
    | TPointer
    | TNothing
    deriving (Eq)

data Param = Param
    { paramType :: Type
    , paramName :: String
    }
    deriving (Eq)

data Expr
    = EInt Int
    | EFloat Float
    | EBool Bool
    | EVar String
    | EChar Char
    | EString String
    | EStringInterp [StringPart]
    | EBinOp Operator Expr Expr
    | EUnaryOp UnaryOp Expr
    | ECall String [Expr]
    | EList [Expr]
    | EIndex Expr Expr
    | EMalloc Expr
    | EMemRead Expr Expr
    | EMemSize Expr
    deriving (Eq)

data StringPart
    = SPText String
    | SPExpr Expr
    deriving (Eq)

data UnaryOp
    = UNeg -- unary minus
    | UNot -- logical not
    | UPostInc Int -- a++, count indicates how many increments (n >= 1)
    | UPostDec Int -- a--, count indicates how many decrements (n >= 1)
    deriving (Eq)

data CompoundOp
    = OpPlusEq -- +=
    | OpMinusEq -- -=
    | OpMulEq
    | -- \*=
      OpDivEq -- /=
    | OpModEq -- %=
    deriving (Eq)

data Stmt
    = SExpr Expr
    | SPush Expr
    | SAssign Type String Expr
    | SCompoundAssign CompoundOp String Expr -- a += 1, etc.
    | SIf Expr [Stmt] [(Expr, [Stmt])] (Maybe [Stmt]) -- if/else-if/else chain
    | SLoopFor String Expr Expr [Stmt] -- for i from a to b
    | SLoopForEach String Expr [Stmt] -- for value in collection
    | SLoopWhile Expr [Stmt] -- while
    | SShow Expr
    | SStop
    | SSkip
    | SFree Expr
    | SMemWrite Expr Expr Expr
    deriving (Eq)

data Function = Function
    { fName    :: String
    , fParams  :: [Param] -- List of parameters with names
    , fRetType :: Type
    , fBody    :: [Stmt]
    }
    deriving (Eq)

instance Show Import where
    show (ImportSpecific funcs path) =
        "ImportSpecific " ++ show funcs ++ " from " ++ show path
    show (ImportAll path) = "ImportAll from " ++ show path

instance Show Type where
    show TInt          = "TInt"
    show TFloat        = "TFloat"
    show TBool         = "TBool"
    show TChar         = "TChar"
    show TString       = "TString"
    show (TList elems) = "TList " ++ show elems
    show TPointer      = "TPointer"
    show TNothing      = "TNothing"

instance Show Param where
    show (Param t name) = "Param " ++ show t ++ " " ++ show name

instance Show Expr where
    show (EInt n) = "EInt " ++ show n
    show (EFloat f) = "EFloat " ++ show f
    show (EBool b) = "EBool " ++ show b
    show (EVar name) = "EVar " ++ show name
    show (EChar c) = "EChar " ++ show c
    show (EString s) = "EString " ++ show s
    show (EStringInterp parts) = "EStringInterp " ++ show parts
    show (EBinOp op l r) =
        "EBinOp " ++ show op ++ " " ++ show l ++ " " ++ show r
    show (EUnaryOp op expr) = "EUnaryOp " ++ show op ++ " " ++ show expr
    show (ECall name args) = "ECall " ++ show name ++ " " ++ show args
    show (EList exprs) = "EList " ++ show exprs
    show (EIndex base idx) = "EIndex " ++ show base ++ " " ++ show idx
    show (EMalloc expr) = "EMalloc " ++ show expr
    show (EMemRead ptr offset) =
        "EMemRead " ++ show ptr ++ " " ++ show offset
    show (EMemSize expr) = "EMemSize " ++ show expr

instance Show StringPart where
    show (SPText s)    = "SPText " ++ show s
    show (SPExpr expr) = "SPExpr " ++ show expr

instance Show UnaryOp where
    show UNeg         = "UNeg"
    show UNot         = "UNot"
    show (UPostInc n) = "UPostInc " ++ show n
    show (UPostDec n) = "UPostDec " ++ show n

instance Show CompoundOp where
    show OpPlusEq  = "OpPlusEq"
    show OpMinusEq = "OpMinusEq"
    show OpMulEq   = "OpMulEq"
    show OpDivEq   = "OpDivEq"
    show OpModEq   = "OpModEq"

instance Show Stmt where
    show (SExpr expr) = "SExpr " ++ show expr
    show (SPush expr) = "SPush " ++ show expr
    show (SAssign ty name expr) =
        "SAssign " ++ show ty ++ " " ++ show name ++ " " ++ show expr
    show (SCompoundAssign op name expr) =
        "SCompoundAssign " ++ show op ++ " " ++ show name ++ " " ++ show expr
    show (SIf cond ifBody elifs elseBody) =
        "SIf "
            ++ show cond
            ++ " "
            ++ show ifBody
            ++ " "
            ++ show elifs
            ++ " "
            ++ show elseBody
    show (SLoopFor name start end body) =
        "SLoopFor "
            ++ show name
            ++ " "
            ++ show start
            ++ " "
            ++ show end
            ++ " "
            ++ show body
    show (SLoopForEach name collection body) =
        "SLoopForEach "
            ++ show name
            ++ " "
            ++ show collection
            ++ " "
            ++ show body
    show (SLoopWhile cond body) =
        "SLoopWhile " ++ show cond ++ " " ++ show body
    show (SShow expr) = "SShow " ++ show expr
    show SStop = "SStop"
    show SSkip = "SSkip"
    show (SFree expr) = "SFree " ++ show expr
    show (SMemWrite ptr offset value) =
        "SMemWrite "
            ++ show ptr
            ++ " "
            ++ show offset
            ++ " "
            ++ show value

instance Show Function where
    show (Function name params retType body) =
        "Function { name = "
            ++ show name
            ++ ", params = "
            ++ show params
            ++ ", retType = "
            ++ show retType
            ++ ", body = "
            ++ show body
            ++ " }"

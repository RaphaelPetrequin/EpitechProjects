{-
-- EPITECH PROJECT, 2025
-- GLaDOS
-- File description:
-- VM Exec
-}

module VM.Exec (
    exec,
    execWithEnv,
    execWithState,
    ExecState (..),
    emptyState,
) where

import           Data.Char       (chr)
import           Data.List       (intercalate)
import qualified Data.Map.Strict as Map
import           Memory.Heap     (free, getBlockSize, malloc, readMem, writeMem)
import           Memory.Types    (Heap, emptyHeap)
import           Util.List       (appendRuntimeLists, mkRuntimeList,
                                  runtimeListItems, runtimeListLength)
import           Util.String     (appendCharLeft, appendCharRight,
                                  appendRuntimeStrings, divideRuntimeString,
                                  mkRuntimeString, removeCharOccurrences,
                                  removeSubstring, repeatRuntimeString,
                                  runtimeContent, runtimeLength)
import           VM.Type         (Args, Environment, Instruction (..), Insts,
                                  Operator (..), RuntimeList, RuntimeString,
                                  Stack, Value (..))

data ExecState = ExecState
    { esEnv     :: Environment
    , esHeap    :: Heap
    , esOutputs :: [Value]
    }
    deriving (Eq, Show)

emptyState :: ExecState
emptyState = ExecState Map.empty emptyHeap []

execWithState :: ExecState -> Args -> Insts -> Stack -> Either String (Value, ExecState)
execWithState state args insts stack = step 0 stack state
  where
    step :: Int -> Stack -> ExecState -> Either String (Value, ExecState)
    step idx stk st
        | idx >= length insts =
            case stk of
                (v : _) -> Right (v, st)
                []      -> Right (VNothing, st)
        | otherwise = execInst (insts !! idx) idx stk st

    execInst :: Instruction -> Int -> Stack -> ExecState -> Either String (Value, ExecState)
    execInst (IPush v) idx stk st = step (idx + 1) (v : stk) st
    execInst (IPushArg i) idx stk st
        | i < 0 || i >= length args = Left $ "Runtime error: invalid argument index " ++ show i
        | otherwise = step (idx + 1) (args !! i : stk) st
    execInst (IPushVar name) idx stk st =
        case Map.lookup name (esEnv st) of
            Just val -> step (idx + 1) (val : stk) st
            Nothing  -> Left $ "Runtime error: undefined variable " ++ name
    execInst (ISetVar name) idx stk st =
        case stk of
            (val : rest) ->
                let coercedVal = coerceIfChar name val (esEnv st)
                    newEnv = Map.insert name coercedVal (esEnv st)
                 in step (idx + 1) rest st{esEnv = newEnv}
            [] -> Left "Runtime error: ISetVar expects value on stack"
    execInst ICall idx stk st =
        case stk of
            (VOp op : rest) ->
                case execOp op rest of
                    Left err       -> Left err
                    Right newStack -> step (idx + 1) newStack st
            (VFunc params fcode : rest) ->
                case rest of
                    (arg : rest') ->
                        let newEnv = Map.fromList (zip params [arg])
                            callState = st{esEnv = newEnv}
                         in case execWithState callState [arg] fcode [] of
                                Left err -> Left err
                                Right (val, st') ->
                                    step (idx + 1) (val : rest') st{esOutputs = esOutputs st'}
                    _ -> Left "Runtime error: not enough arguments for function"
            _ -> Left "Runtime error: ICall expects VOp or VFunc on stack"
    execInst (ICallFunc fname) idx stk st =
        case Map.lookup fname (esEnv st) of
            Just (VFunc params fcode) ->
                let baseEnv = Map.insert fname (VFunc params fcode) (esEnv st)
                    numParams = length params
                 in if numParams == 0
                        then case execWithState st{esEnv = baseEnv} [] fcode [] of
                            Left err -> Left err
                            Right (val, st') ->
                                step (idx + 1) (val : stk) st'{esEnv = esEnv st}
                        else
                            let (argList, rest) = splitAt numParams stk
                             in if length argList < numParams
                                    then Left $ "Runtime error: not enough arguments for " ++ fname
                                    else
                                        let paramEnv = Map.fromList (zip params (reverse argList))
                                            newEnv = Map.union paramEnv baseEnv
                                         in case execWithState st{esEnv = newEnv} (reverse argList) fcode [] of
                                                Left err -> Left err
                                                Right (val, st') ->
                                                    step (idx + 1) (val : rest) st'{esEnv = esEnv st}
            Just _ -> Left $ "Runtime error: " ++ fname ++ " is not a function"
            Nothing -> Left $ "Runtime error: undefined function " ++ fname
    execInst IRet _ stk st =
        case stk of
            (v : _) -> Right (v, st)
            []      -> Left "Runtime error: empty stack on IRet"
    execInst (IJumpIfFalse n) idx stk st =
        case stk of
            (VBool cond : rest) ->
                if cond then step (idx + 1) rest st else step (idx + 1 + n) rest st
            (VNothing : rest) -> step (idx + 1 + n) rest st
            _ -> Left "Runtime error: expected boolean for IJumpIfFalse"
    execInst (IJump n) idx stk st = step (idx + 1 + n) stk st
    execInst IPrint idx stk st =
        case stk of
            (val : rest) ->
                step (idx + 1) rest st{esOutputs = esOutputs st ++ [val]}
            [] -> Left "Runtime error: IPrint expects value on stack"
    execInst IIndex idx stk st =
        case stk of
            (VInt indexVal : collection : rest) ->
                case collection of
                    VString str ->
                        case indexString str indexVal of
                            Left err      -> Left err
                            Right element -> step (idx + 1) (element : rest) st
                    VList values ->
                        case indexList values indexVal of
                            Left err      -> Left err
                            Right element -> step (idx + 1) (element : rest) st
                    _ -> Left "Runtime error: index operator expects a string or list"
            _ -> Left "Runtime error: index operator expects an integer index"
    execInst IGetLen idx stk st =
        case stk of
            (collection : rest) ->
                case collection of
                    VString str ->
                        step (idx + 1) (VInt (runtimeLength str) : rest) st
                    VList values ->
                        step (idx + 1) (VInt (runtimeListLength values) : rest) st
                    _ -> Left "Runtime error: len expects a string or list"
            _ -> Left "Runtime error: len expects a string or list"
    execInst IToString idx stk st =
        case stk of
            (val : rest) ->
                step (idx + 1) (VString (valueToRuntimeString val) : rest) st
            _ -> Left "Runtime error: toString expects value on stack"
    execInst (IBuildList n) idx stk st
        | n < 0 = Left "Runtime error: cannot build list with negative size"
        | length stk < n = Left "Runtime error: not enough values to build list"
        | otherwise =
            let (vals, rest) = splitAt n stk
             in step (idx + 1) (VList (mkRuntimeList (reverse vals)) : rest) st
    execInst IMalloc idx stk st =
        case stk of
            (VInt size : rest) ->
                case malloc size (esHeap st) of
                    Left err -> Left $ "Runtime error: " ++ show err
                    Right (ptr, newHeap) ->
                        step (idx + 1) (VPointer ptr : rest) st{esHeap = newHeap}
            _ -> Left "Runtime error: IMalloc expects integer size on stack"
    execInst IFree idx stk st =
        case stk of
            (VPointer ptr : rest) ->
                case free ptr (esHeap st) of
                    Left err      -> Left $ "Runtime error: " ++ show err
                    Right newHeap -> step (idx + 1) rest st{esHeap = newHeap}
            _ -> Left "Runtime error: IFree expects pointer on stack"
    execInst IMemRead idx stk st =
        case stk of
            (VInt offset : VPointer ptr : rest) ->
                case readMem ptr offset (esHeap st) of
                    Left err  -> Left $ "Runtime error: " ++ show err
                    Right val -> step (idx + 1) (VInt val : rest) st
            _ -> Left "Runtime error: IMemRead expects pointer and offset on stack"
    execInst IMemWrite idx stk st =
        case stk of
            (VInt val : VInt offset : VPointer ptr : rest) ->
                case writeMem ptr offset val (esHeap st) of
                    Left err      -> Left $ "Runtime error: " ++ show err
                    Right newHeap -> step (idx + 1) rest st{esHeap = newHeap}
            _ -> Left "Runtime error: IMemWrite expects pointer, offset and value on stack"
    execInst IMemSize idx stk st =
        case stk of
            (VPointer ptr : rest) ->
                case getBlockSize ptr (esHeap st) of
                    Left err   -> Left $ "Runtime error: " ++ show err
                    Right size -> step (idx + 1) (VInt size : rest) st
            _ -> Left "Runtime error: IMemSize expects pointer on stack"
    execInst (IDebugLoc _) idx stk st = step (idx + 1) stk st -- Ignore debug instructions in normal execution

execWithEnv :: Environment -> Args -> Insts -> Stack -> Either String (Value, Environment, [Value])
execWithEnv env args insts stack =
    case execWithState (ExecState env emptyHeap []) args insts stack of
        Left err -> Left err
        Right (val, finalState) -> Right (val, esEnv finalState, esOutputs finalState)

exec :: Args -> Insts -> Stack -> Either String Value
exec args insts stack =
    case execWithEnv Map.empty args insts stack of
        Left err          -> Left err
        Right (val, _, _) -> Right val

-- | Execute operator on stack
execOp :: Operator -> Stack -> Either String Stack
execOp ONot stack =
    case stack of
        (val : rest) ->
            case promoteChar val of
                VBool a -> Right (VBool (not a) : rest)
                VInt a  -> Right (VBool (a == 0) : rest)
                _       -> Left "Runtime error: ONot expects 1 operand"
        _ -> Left "Runtime error: ONot expects 1 operand"
execOp op stack =
    case stack of
        (rawB : rawA : rest) ->
            case specialOpResult op rawB rawA of
                Just (Left err) -> Left err
                Just (Right val) -> Right (val : rest)
                Nothing ->
                    -- For OAdd with strings/chars, try raw values first for concatenation
                    if op == OAdd && hasStringOrChar rawA rawB
                        then case applyOp op rawB rawA of
                            Right val -> Right (val : rest)
                            Left _    -> tryPromoted
                        else tryPromoted
          where
            tryPromoted =
                let b = promoteChar rawB
                    a = promoteChar rawA
                 in case applyOp op b a of
                        Left err  -> Left err
                        Right val -> Right (val : rest)
        _ -> Left "Runtime error: operator expects 2 operands"

hasStringOrChar :: Value -> Value -> Bool
hasStringOrChar a b = isStringOrChar a || isStringOrChar b
  where
    isStringOrChar (VString _) = True
    isStringOrChar (VChar _)   = True
    isStringOrChar _           = False

promoteChar :: Value -> Value
promoteChar (VChar c) = VInt (fromEnum c)
promoteChar v         = v

applyOp :: Operator -> Value -> Value -> Either String Value
applyOp OAdd (VInt a) (VInt b) = Right (VInt (a + b))
applyOp OAdd (VFloat a) (VFloat b) = Right (VFloat (a + b))
applyOp OAdd (VInt a) (VFloat b) = Right (VFloat (fromIntegral a + b))
applyOp OAdd (VFloat a) (VInt b) = Right (VFloat (a + fromIntegral b))
applyOp OAdd (VString a) (VString b) = Right (VString (appendRuntimeStrings a b))
applyOp OAdd (VString a) (VChar b) = Right (VString (appendCharRight a b))
applyOp OAdd (VChar a) (VString b) = Right (VString (appendCharLeft a b))
applyOp OAdd (VChar a) (VChar b) = Right (VString (mkRuntimeString [a, b]))
applyOp OAdd (VList a) (VList b) = Right (VList (appendRuntimeLists a b))
applyOp OSub (VInt a) (VInt b) = Right (VInt (a - b))
applyOp OSub (VFloat a) (VFloat b) = Right (VFloat (a - b))
applyOp OSub (VInt a) (VFloat b) = Right (VFloat (fromIntegral a - b))
applyOp OSub (VFloat a) (VInt b) = Right (VFloat (a - fromIntegral b))
applyOp OMul (VInt a) (VInt b) = Right (VInt (a * b))
applyOp OMul (VFloat a) (VFloat b) = Right (VFloat (a * b))
applyOp OMul (VInt a) (VFloat b) = Right (VFloat (fromIntegral a * b))
applyOp OMul (VFloat a) (VInt b) = Right (VFloat (a * fromIntegral b))
applyOp OMul (VString s) (VInt n) = repeatStringTimes s n
applyOp OMul (VInt n) (VString s) = repeatStringTimes s n
applyOp OMul (VChar c) (VInt n) = repeatStringTimes (mkRuntimeString [c]) n
applyOp OMul (VInt n) (VChar c) = repeatStringTimes (mkRuntimeString [c]) n
applyOp ODiv (VInt _) (VInt 0) = Left "Runtime error: division by zero"
applyOp ODiv (VInt a) (VInt b) = Right (VInt (a `div` b))
applyOp ODiv (VFloat a) (VFloat b) = Right (VFloat (a / b))
applyOp ODiv (VInt a) (VFloat b) = Right (VFloat (fromIntegral a / b))
applyOp ODiv (VFloat a) (VInt b) = Right (VFloat (a / fromIntegral b))
applyOp ODiv (VString s) (VInt n)
    | n <= 0 = Left "Runtime error: division by zero or negative divisor for string"
    | otherwise = Right (VString (divideRuntimeString s n))
applyOp OMod (VInt _) (VInt 0) = Left "Runtime error: modulo by zero"
applyOp OMod (VInt a) (VInt b) = Right (VInt (a `mod` b))
applyOp OEq a b = Right (VBool (a == b))
applyOp ONotEq a b = Right (VBool (a /= b))
applyOp OLess (VInt a) (VInt b) = Right (VBool (a < b))
applyOp OLess (VFloat a) (VFloat b) = Right (VBool (a < b))
applyOp OLess (VInt a) (VFloat b) = Right (VBool (fromIntegral a < b))
applyOp OLess (VFloat a) (VInt b) = Right (VBool (a < fromIntegral b))
applyOp OLessEq (VInt a) (VInt b) = Right (VBool (a <= b))
applyOp OLessEq (VFloat a) (VFloat b) = Right (VBool (a <= b))
applyOp OLessEq (VInt a) (VFloat b) = Right (VBool (fromIntegral a <= b))
applyOp OLessEq (VFloat a) (VInt b) = Right (VBool (a <= fromIntegral b))
applyOp OGreater (VInt a) (VInt b) = Right (VBool (a > b))
applyOp OGreater (VFloat a) (VFloat b) = Right (VBool (a > b))
applyOp OGreater (VInt a) (VFloat b) = Right (VBool (fromIntegral a > b))
applyOp OGreater (VFloat a) (VInt b) = Right (VBool (a > fromIntegral b))
applyOp OGreaterEq (VInt a) (VInt b) = Right (VBool (a >= b))
applyOp OGreaterEq (VFloat a) (VFloat b) = Right (VBool (a >= b))
applyOp OGreaterEq (VInt a) (VFloat b) = Right (VBool (fromIntegral a >= b))
applyOp OGreaterEq (VFloat a) (VInt b) = Right (VBool (a >= fromIntegral b))
applyOp OAnd (VBool a) (VBool b) = Right (VBool (a && b))
applyOp OOr (VBool a) (VBool b) = Right (VBool (a || b))
applyOp _ _ _ = Left "Runtime error: invalid operands for operator"

repeatStringTimes :: RuntimeString -> Int -> Either String Value
repeatStringTimes str count
    | count < 0 = Left "Runtime error: cannot multiply string by negative integer"
    | otherwise = Right (VString (repeatRuntimeString str count))

specialOpResult :: Operator -> Value -> Value -> Maybe (Either String Value)
specialOpResult OMul (VChar c) (VInt n) = Just (repeatStringTimes (mkRuntimeString [c]) n)
specialOpResult OMul (VInt n) (VChar c) = Just (repeatStringTimes (mkRuntimeString [c]) n)
specialOpResult OSub (VString s) (VChar c) = Just (Right (VString (removeCharOccurrences s c)))
specialOpResult OSub (VString s) (VString t) = Just (Right (VString (removeSubstring s t)))
specialOpResult ODiv (VString s) (VInt n)
    | n <= 0 = Just (Left "Runtime error: division by zero or negative divisor for string")
    | otherwise = Just (Right (VString (divideRuntimeString s n)))
specialOpResult _ _ _ = Nothing

coerceIfChar :: String -> Value -> Environment -> Value
coerceIfChar name newVal env =
    case Map.lookup name env of
        Just (VChar _) ->
            case newVal of
                VInt n -> VChar (chr n)
                _      -> newVal
        _ -> newVal

indexString :: RuntimeString -> Int -> Either String Value
indexString str idx
    | idx < 0 = Left $ "Runtime error: negative index " ++ show idx
    | idx >= runtimeLength str =
        Left $
            "Runtime error: index "
                ++ show idx
                ++ " out of bounds for string of length "
                ++ show (runtimeLength str)
    | otherwise = Right (VChar (runtimeContent str !! idx))

indexList :: RuntimeList -> Int -> Either String Value
indexList values idx
    | idx < 0 = Left $ "Runtime error: negative index " ++ show idx
    | idx >= runtimeListLength values =
        Left $
            "Runtime error: index "
                ++ show idx
                ++ " out of bounds for list of length "
                ++ show (runtimeListLength values)
    | otherwise = Right (runtimeListItems values !! idx)

valueToRuntimeString :: Value -> RuntimeString
valueToRuntimeString = mkRuntimeString . formatValueInline

formatValueInline :: Value -> String
formatValueInline val =
    case val of
        VString str -> show (runtimeContent str)
        VInt n -> show n
        VFloat f -> show f
        VBool b -> if b then "true" else "false"
        VChar c -> show c
        VList lst ->
            let elems = map formatValueInline (runtimeListItems lst)
             in "[" ++ intercalate ", " elems ++ "]"
        VFunc params _ -> "<func(" ++ unwords params ++ ")>"
        VOp op -> show op
        VPointer ptr -> show ptr
        VNothing -> "nothing"

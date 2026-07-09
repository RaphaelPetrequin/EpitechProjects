{-
-- EPITECH PROJECT, 2025
-- GLaDOS
-- File description:
-- UwUgrind Runner - VM execution with memory tracking
-}

module UwUgrind.Runner (
    runWithUwUgrind,
    runWithUwUgrindState,
    UwUgrindResult (..),
    getUwUgrindState,
) where

import qualified Data.Map.Strict  as Map
import           Memory.Heap      (free, getBlockSize, malloc, readMem,
                                   writeMem)
import           Memory.Types     (Heap, Pointer (..), emptyHeap, ptrAddress)
import           UwUgrind.Report  (generateReport)
import           UwUgrind.Tracker (initState, trackAllocWithLine, trackError,
                                   trackFreeWithLine, trackRead, trackWrite)
import           UwUgrind.Types   (UwUgrindReport, UwUgrindState)
import           VM.Type          (Args, Environment, Instruction (..), Insts,
                                   Operator (..), RuntimeList, RuntimeString,
                                   Stack, Value (..))

import           Data.Char        (chr)
import           Data.List        (intercalate)
import           Util.List        (appendRuntimeLists, mkRuntimeList,
                                   runtimeListItems, runtimeListLength)
import           Util.String      (appendCharLeft, appendCharRight,
                                   appendRuntimeStrings, divideRuntimeString,
                                   mkRuntimeString, removeCharOccurrences,
                                   removeSubstring, repeatRuntimeString,
                                   runtimeContent, runtimeLength)

-- | Result of UwUgrind execution
data UwUgrindResult = UwUgrindResult
    { ugResult  :: Either String Value
    , ugReport  :: UwUgrindReport
    , ugOutputs :: [Value]
    , ugState   :: UwUgrindState
    }
    deriving (Show)

data DebugState = DebugState
    { dsEnv     :: Environment
    , dsHeap    :: Heap
    , dsOutputs :: [Value]
    , dsUgState :: UwUgrindState
    , dsLine    :: Maybe Int -- Current source line (from IDebugLoc)
    }

emptyDebugState :: DebugState
emptyDebugState = DebugState Map.empty emptyHeap [] initState Nothing

getUwUgrindState :: UwUgrindResult -> UwUgrindState
getUwUgrindState = ugState

runWithUwUgrind :: Environment -> Args -> Insts -> UwUgrindResult
runWithUwUgrind env = runWithUwUgrindState (emptyDebugState{dsEnv = env})

runWithUwUgrindState :: DebugState -> Args -> Insts -> UwUgrindResult
runWithUwUgrindState state args insts =
    case step insts args 0 [] state of
        (Left err, finalState) ->
            UwUgrindResult
                { ugResult = Left err
                , ugReport = generateReport (dsUgState finalState)
                , ugOutputs = dsOutputs finalState
                , ugState = dsUgState finalState
                }
        (Right val, finalState) ->
            UwUgrindResult
                { ugResult = Right val
                , ugReport = generateReport (dsUgState finalState)
                , ugOutputs = dsOutputs finalState
                , ugState = dsUgState finalState
                }

step :: Insts -> Args -> Int -> Stack -> DebugState -> (Either String Value, DebugState)
step insts args idx stk st
    | idx >= length insts =
        case stk of
            (v : _) -> (Right v, st)
            []      -> (Right VNothing, st)
    | otherwise = execInst insts args (insts !! idx) idx stk st

execInst :: Insts -> Args -> Instruction -> Int -> Stack -> DebugState -> (Either String Value, DebugState)
execInst insts args (IPush v) idx stk st = step insts args (idx + 1) (v : stk) st
execInst insts args (IPushArg i) idx stk st
    | i < 0 || i >= length args = (Left $ "Runtime error: invalid argument index " ++ show i, st)
    | otherwise = step insts args (idx + 1) (args !! i : stk) st
execInst insts args (IPushVar name) idx stk st =
    case Map.lookup name (dsEnv st) of
        Just val -> step insts args (idx + 1) (val : stk) st
        Nothing  -> (Left $ "Runtime error: undefined variable " ++ name, st)
execInst insts args (ISetVar name) idx stk st =
    case stk of
        (val : rest) ->
            let coercedVal = coerceIfChar name val (dsEnv st)
                newEnv = Map.insert name coercedVal (dsEnv st)
             in step insts args (idx + 1) rest st{dsEnv = newEnv}
        [] -> (Left "Runtime error: ISetVar expects value on stack", st)
execInst insts args ICall idx stk st =
    case stk of
        (VOp op : rest) ->
            case execOp op rest of
                Left err       -> (Left err, st)
                Right newStack -> step insts args (idx + 1) newStack st
        (VFunc params fcode : rest) ->
            case rest of
                (arg : rest') ->
                    let newEnv = Map.fromList (zip params [arg])
                     in case step fcode [arg] 0 [] st{dsEnv = newEnv} of
                            (Left err, finalSt) -> (Left err, finalSt)
                            (Right val, finalSt) ->
                                step insts args (idx + 1) (val : rest') finalSt{dsEnv = dsEnv st}
                _ -> (Left "Runtime error: not enough arguments for function", st)
        _ -> (Left "Runtime error: ICall expects VOp or VFunc on stack", st)
execInst insts args (ICallFunc fname) idx stk st =
    case Map.lookup fname (dsEnv st) of
        Just (VFunc params fcode) ->
            let baseEnv = Map.insert fname (VFunc params fcode) (dsEnv st)
                numParams = length params
             in if numParams == 0
                    then case step fcode [] 0 [] st{dsEnv = baseEnv} of
                        (Left err, finalSt) -> (Left err, finalSt)
                        (Right val, finalSt) ->
                            step insts args (idx + 1) (val : stk) finalSt{dsEnv = dsEnv st}
                    else
                        let (argList, rest) = splitAt numParams stk
                         in if length argList < numParams
                                then (Left $ "Runtime error: not enough arguments for " ++ fname, st)
                                else
                                    let paramEnv = Map.fromList (zip params (reverse argList))
                                        newEnv = Map.union paramEnv baseEnv
                                     in case step fcode (reverse argList) 0 [] st{dsEnv = newEnv} of
                                            (Left err, finalSt) -> (Left err, finalSt)
                                            (Right val, finalSt) ->
                                                step insts args (idx + 1) (val : rest) finalSt{dsEnv = dsEnv st}
        Just _ -> (Left $ "Runtime error: " ++ fname ++ " is not a function", st)
        Nothing -> (Left $ "Runtime error: undefined function " ++ fname, st)
execInst _ _ IRet _ stk st =
    case stk of
        (v : _) -> (Right v, st)
        []      -> (Left "Runtime error: empty stack on IRet", st)
execInst insts args (IJumpIfFalse n) idx stk st =
    case stk of
        (VBool cond : rest) ->
            if cond then step insts args (idx + 1) rest st else step insts args (idx + 1 + n) rest st
        (VNothing : rest) -> step insts args (idx + 1 + n) rest st
        _ -> (Left "Runtime error: expected boolean for IJumpIfFalse", st)
execInst insts args (IJump n) idx stk st = step insts args (idx + 1 + n) stk st
execInst insts args IPrint idx stk st =
    case stk of
        (val : rest) ->
            step insts args (idx + 1) rest st{dsOutputs = dsOutputs st ++ [val]}
        [] -> (Left "Runtime error: IPrint expects value on stack", st)
execInst insts args IIndex idx stk st =
    case stk of
        (VInt indexVal : collection : rest) ->
            case collection of
                VString str ->
                    case indexString str indexVal of
                        Left err -> (Left err, st)
                        Right element -> step insts args (idx + 1) (element : rest) st
                VList values ->
                    case indexList values indexVal of
                        Left err -> (Left err, st)
                        Right element -> step insts args (idx + 1) (element : rest) st
                _ -> (Left "Runtime error: index operator expects a string or list", st)
        _ -> (Left "Runtime error: index operator expects an integer index", st)
execInst insts args IGetLen idx stk st =
    case stk of
        (collection : rest) ->
            case collection of
                VString str ->
                    step insts args (idx + 1) (VInt (runtimeLength str) : rest) st
                VList values ->
                    step insts args (idx + 1) (VInt (runtimeListLength values) : rest) st
                _ -> (Left "Runtime error: len expects a string or list", st)
        _ -> (Left "Runtime error: len expects a string or list", st)
execInst insts args IToString idx stk st =
    case stk of
        (val : rest) ->
            step insts args (idx + 1) (VString (valueToRuntimeString val) : rest) st
        _ -> (Left "Runtime error: toString expects value on stack", st)
execInst insts args (IBuildList n) idx stk st
    | n < 0 = (Left "Runtime error: cannot build list with negative size", st)
    | length stk < n = (Left "Runtime error: not enough values to build list", st)
    | otherwise =
        let (vals, rest) = splitAt n stk
         in step insts args (idx + 1) (VList (mkRuntimeList (reverse vals)) : rest) st
-- Memory instructions with tracking
execInst insts args IMalloc idx stk st =
    case stk of
        (VInt size : rest) ->
            case malloc size (dsHeap st) of
                Left err ->
                    let newUgState = trackError err idx (dsUgState st)
                     in (Left $ "Runtime error: " ++ show err, st{dsUgState = newUgState})
                Right (ptr, newHeap) ->
                    let addr = ptrAddress ptr
                        newUgState = trackAllocWithLine addr size idx (dsLine st) (dsUgState st)
                     in step insts args (idx + 1) (VPointer ptr : rest) st{dsHeap = newHeap, dsUgState = newUgState}
        _ -> (Left "Runtime error: IMalloc expects integer size on stack", st)
execInst insts args IFree idx stk st =
    case stk of
        (VPointer ptr : rest) ->
            let addr = ptrAddress ptr
             in case free ptr (dsHeap st) of
                    Left err ->
                        let newUgState = trackError err idx (dsUgState st)
                         in (Left $ "Runtime error: " ++ show err, st{dsUgState = newUgState})
                    Right newHeap ->
                        let newUgState = trackFreeWithLine addr idx (dsLine st) (dsUgState st)
                         in step insts args (idx + 1) rest st{dsHeap = newHeap, dsUgState = newUgState}
        _ -> (Left "Runtime error: IFree expects pointer on stack", st)
execInst insts args IMemRead idx stk st =
    case stk of
        (VInt offset : VPointer ptr : rest) ->
            let addr = ptrAddress ptr
             in case readMem ptr offset (dsHeap st) of
                    Left err ->
                        let newUgState = trackError err idx (dsUgState st)
                         in (Left $ "Runtime error: " ++ show err, st{dsUgState = newUgState})
                    Right val ->
                        let newUgState = trackRead addr offset idx (dsUgState st)
                         in step insts args (idx + 1) (VInt val : rest) st{dsUgState = newUgState}
        _ -> (Left "Runtime error: IMemRead expects pointer and offset on stack", st)
execInst insts args IMemWrite idx stk st =
    case stk of
        (VInt val : VInt offset : VPointer ptr : rest) ->
            let addr = ptrAddress ptr
             in case writeMem ptr offset val (dsHeap st) of
                    Left err ->
                        let newUgState = trackError err idx (dsUgState st)
                         in (Left $ "Runtime error: " ++ show err, st{dsUgState = newUgState})
                    Right newHeap ->
                        let newUgState = trackWrite addr offset idx (dsUgState st)
                         in step insts args (idx + 1) rest st{dsHeap = newHeap, dsUgState = newUgState}
        _ -> (Left "Runtime error: IMemWrite expects pointer, offset and value on stack", st)
execInst insts args IMemSize idx stk st =
    case stk of
        (VPointer ptr : rest) ->
            case getBlockSize ptr (dsHeap st) of
                Left err ->
                    let newUgState = trackError err idx (dsUgState st)
                     in (Left $ "Runtime error: " ++ show err, st{dsUgState = newUgState})
                Right size -> step insts args (idx + 1) (VInt size : rest) st
        _ -> (Left "Runtime error: IMemSize expects pointer on stack", st)
execInst insts args (IDebugLoc line) idx stk st =
    step insts args (idx + 1) stk st{dsLine = Just line}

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
                    let b = promoteChar rawB
                        a = promoteChar rawA
                     in case applyOp op b a of
                            Left err  -> Left err
                            Right val -> Right (val : rest)
        _ -> Left "Runtime error: operator expects 2 operands"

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

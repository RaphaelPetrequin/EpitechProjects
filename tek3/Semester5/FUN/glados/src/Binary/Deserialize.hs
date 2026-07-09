{-
-- EPITECH PROJECT, 2025
-- GLaDOS
-- File description:
-- Binary deserialization (decoding) for VM bytecode
-}

module Binary.Deserialize (
    deserialize,
    deserializeProgram,
    readBytecode,
) where

import           Binary.Types
import           Control.Monad        (replicateM)
import           Data.Binary.Get      (Get, getByteString, getDoublebe,
                                       getInt32be, getInt64be, getWord32be,
                                       getWord8, runGetOrFail)
import qualified Data.ByteString      as BS
import qualified Data.ByteString.Lazy as LBS
import qualified Data.Map.Strict      as Map
import           Util.List            (mkRuntimeList)
import           Util.String          (mkRuntimeString)
import           VM.Type

getOperator :: Get Operator
getOperator = do
    code <- getWord8
    case code of
        c
            | c == opCodeAdd -> return OAdd
            | c == opCodeSub -> return OSub
            | c == opCodeMul -> return OMul
            | c == opCodeDiv -> return ODiv
            | c == opCodeMod -> return OMod
            | c == opCodeEq -> return OEq
            | c == opCodeNotEq -> return ONotEq
            | c == opCodeLess -> return OLess
            | c == opCodeLessEq -> return OLessEq
            | c == opCodeGreater -> return OGreater
            | c == opCodeGreaterEq -> return OGreaterEq
            | c == opCodeAnd -> return OAnd
            | c == opCodeOr -> return OOr
            | c == opCodeNot -> return ONot
            | otherwise -> fail $ "Unknown operator code: " ++ show c

getString :: Get String
getString = do
    len <- getWord32be
    bytes <- getByteString (fromIntegral len)
    return $ map (toEnum . fromIntegral) (BS.unpack bytes)

getStringList :: Get [String]
getStringList = do
    count <- getWord32be
    replicateM (fromIntegral count) getString

getValue :: Get Value
getValue = do
    tag <- getWord8
    case tag of
        t
            | t == tagInt -> VInt . fromIntegral <$> getInt64be
            | t == tagFloat -> VFloat <$> getDoublebe
            | t == tagBool -> do
                b <- getWord8
                return $ VBool (b /= 0)
            | t == tagChar -> VChar . toEnum . fromIntegral <$> getWord8
            | t == tagString -> VString . mkRuntimeString <$> getString
            | t == tagList -> do
                count <- getWord32be
                items <- replicateM (fromIntegral count) getValue
                return $ VList (mkRuntimeList items)
            | t == tagFunc -> do
                params <- getStringList
                instCount <- getWord32be
                body <- replicateM (fromIntegral instCount) getInstruction
                return $ VFunc params body
            | t == tagOp -> VOp <$> getOperator
            | t == tagPointer -> VPointer . Pointer . fromIntegral <$> getInt64be
            | t == tagNothing -> return VNothing
            | otherwise -> fail $ "Unknown value tag: " ++ show t

getInstruction :: Get Instruction
getInstruction = do
    opcode <- getWord8
    case opcode of
        op
            | op == opPush -> IPush <$> getValue
            | op == opPushArg -> IPushArg . fromIntegral <$> getWord32be
            | op == opPushVar -> IPushVar <$> getString
            | op == opSetVar -> ISetVar <$> getString
            | op == opCall -> return ICall
            | op == opCallFunc -> ICallFunc <$> getString
            | op == opRet -> return IRet
            | op == opJumpIfFalse -> IJumpIfFalse . fromIntegral <$> getInt32be
            | op == opJump -> IJump . fromIntegral <$> getInt32be
            | op == opPrint -> return IPrint
            | op == opIndex -> return IIndex
            | op == opBuildList -> IBuildList . fromIntegral <$> getWord32be
            | op == opGetLen -> return IGetLen
            | op == opToString -> return IToString
            | op == opMalloc -> return IMalloc
            | op == opFree -> return IFree
            | op == opMemRead -> return IMemRead
            | op == opMemWrite -> return IMemWrite
            | op == opMemSize -> return IMemSize
            | otherwise -> fail $ "Unknown opcode: " ++ show op

getEnvEntry :: Get (String, Value)
getEnvEntry = do
    name <- getString
    val <- getValue
    return (name, val)

getImport :: Get BinaryImport
getImport = do
    tag <- getWord8
    case tag of
        t
            | t == tagImportSpecific -> do
                names <- getStringList
                BISpecific names <$> getString
            | t == tagImportAll -> BIAll <$> getString
            | otherwise -> fail $ "Unknown import tag: " ++ show t

getProgram :: Get BytecodeProgram
getProgram = do
    magic <- getByteString 4
    if magic /= magicNumber
        then fail "Invalid file format: bad magic number"
        else do
            _version <- getWord8
            funcCount <- getWord32be
            funcs <- replicateM (fromIntegral funcCount) getEnvEntry
            instCount <- getWord32be
            insts <- replicateM (fromIntegral instCount) getInstruction
            importCount <- getWord32be
            imports <- replicateM (fromIntegral importCount) getImport
            return $ BytecodeProgram (Map.fromList funcs) insts imports

deserialize :: LBS.ByteString -> Either BinaryError [Instruction]
deserialize bs = case runGetOrFail getProgram bs of
    Left (_, _, err)   -> Left (CorruptedData err)
    Right (_, _, prog) -> Right (bcInstructions prog)

deserializeProgram :: LBS.ByteString -> Either BinaryError BytecodeProgram
deserializeProgram bs = case runGetOrFail getProgram bs of
    Left (_, _, err)   -> Left (CorruptedData err)
    Right (_, _, prog) -> Right prog

readBytecode :: FilePath -> IO (Either BinaryError BytecodeProgram)
readBytecode path = do
    bs <- LBS.readFile path
    return $ deserializeProgram bs

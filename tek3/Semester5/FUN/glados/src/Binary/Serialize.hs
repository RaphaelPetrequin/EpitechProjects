{-
-- EPITECH PROJECT, 2025
-- GLaDOS
-- File description:
-- Binary serialization (encoding) for VM bytecode
-}

module Binary.Serialize (
    serialize,
    serializeWith,
    serializeProgram,
    serializeProgramWith,
    writeBytecode,
) where

import           Binary.Types
import           Data.Binary.Put      (Put, putByteString, putDoublebe,
                                       putInt32be, putInt64be, putWord32be,
                                       putWord8, runPut)
import qualified Data.ByteString      as BS
import qualified Data.ByteString.Lazy as LBS
import qualified Data.Map.Strict      as Map
import           Data.Word            (Word8)
import           Util.List            (runtimeListItems)
import           Util.String          (runtimeContent)
import           VM.Type

putOperator :: Operator -> Put
putOperator OAdd       = putWord8 opCodeAdd
putOperator OSub       = putWord8 opCodeSub
putOperator OMul       = putWord8 opCodeMul
putOperator ODiv       = putWord8 opCodeDiv
putOperator OMod       = putWord8 opCodeMod
putOperator OEq        = putWord8 opCodeEq
putOperator ONotEq     = putWord8 opCodeNotEq
putOperator OLess      = putWord8 opCodeLess
putOperator OLessEq    = putWord8 opCodeLessEq
putOperator OGreater   = putWord8 opCodeGreater
putOperator OGreaterEq = putWord8 opCodeGreaterEq
putOperator OAnd       = putWord8 opCodeAnd
putOperator OOr        = putWord8 opCodeOr
putOperator ONot       = putWord8 opCodeNot

putString :: String -> Put
putString s = do
    let bytes = BS.pack (map (fromIntegral . fromEnum) s)
    putWord32be (fromIntegral $ BS.length bytes)
    putByteString bytes

putStringList :: [String] -> Put
putStringList ss = do
    putWord32be (fromIntegral $ length ss)
    mapM_ putString ss

putValue :: Value -> Put
putValue (VInt n) = do
    putWord8 tagInt
    putInt64be (fromIntegral n)
putValue (VFloat f) = do
    putWord8 tagFloat
    putDoublebe f
putValue (VBool b) = do
    putWord8 tagBool
    putWord8 (if b then 1 else 0)
putValue (VChar c) = do
    putWord8 tagChar
    putWord8 (fromIntegral $ fromEnum c)
putValue (VString s) = do
    putWord8 tagString
    putString (runtimeContent s)
putValue (VList vs) = do
    putWord8 tagList
    let items = runtimeListItems vs
    putWord32be (fromIntegral $ length items)
    mapM_ putValue items
putValue (VFunc params body) = do
    putWord8 tagFunc
    putStringList params
    putWord32be (fromIntegral $ length body)
    mapM_ putInstruction body
putValue (VOp op) = do
    putWord8 tagOp
    putOperator op
putValue (VPointer ptr) = do
    putWord8 tagPointer
    putInt64be (fromIntegral $ ptrAddress ptr)
putValue VNothing = putWord8 tagNothing

putInstruction :: Instruction -> Put
putInstruction (IPush val) = do
    putWord8 opPush
    putValue val
putInstruction (IPushArg idx) = do
    putWord8 opPushArg
    putWord32be (fromIntegral idx)
putInstruction (IPushVar name) = do
    putWord8 opPushVar
    putString name
putInstruction (ISetVar name) = do
    putWord8 opSetVar
    putString name
putInstruction ICall = putWord8 opCall
putInstruction (ICallFunc name) = do
    putWord8 opCallFunc
    putString name
putInstruction IRet = putWord8 opRet
putInstruction (IJumpIfFalse offset) = do
    putWord8 opJumpIfFalse
    putInt32be (fromIntegral offset)
putInstruction (IJump offset) = do
    putWord8 opJump
    putInt32be (fromIntegral offset)
putInstruction IPrint = putWord8 opPrint
putInstruction IIndex = putWord8 opIndex
putInstruction (IBuildList n) = do
    putWord8 opBuildList
    putWord32be (fromIntegral n)
putInstruction IGetLen = putWord8 opGetLen
putInstruction IToString = putWord8 opToString
putInstruction IMalloc = putWord8 opMalloc
putInstruction IFree = putWord8 opFree
putInstruction IMemRead = putWord8 opMemRead
putInstruction IMemWrite = putWord8 opMemWrite
putInstruction IMemSize = putWord8 opMemSize
putInstruction (IDebugLoc _) = return () -- Debug instructions are not serialized

putEnvEntry :: (String, Value) -> Put
putEnvEntry (name, val) = do
    putString name
    putValue val

putImport :: BinaryImport -> Put
putImport (BISpecific names path) = do
    putWord8 tagImportSpecific
    putStringList names
    putString path
putImport (BIAll path) = do
    putWord8 tagImportAll
    putString path

putProgramWith :: Word8 -> BytecodeProgram -> Put
putProgramWith ver prog = do
    putByteString magicNumber
    putWord8 ver
    let funcs = Map.toList (bcFunctions prog)
    putWord32be (fromIntegral $ length funcs)
    mapM_ putEnvEntry funcs
    let insts = bcInstructions prog
    putWord32be (fromIntegral $ length insts)
    mapM_ putInstruction insts
    let imports = bcImports prog
    putWord32be (fromIntegral $ length imports)
    mapM_ putImport imports

serializeWith :: Word8 -> [Instruction] -> LBS.ByteString
serializeWith ver insts = runPut $ do
    putByteString magicNumber
    putWord8 ver
    putWord32be 0 -- No functions
    putWord32be (fromIntegral $ length insts)
    mapM_ putInstruction insts
    putWord32be 0 -- No imports

serialize :: [Instruction] -> IO LBS.ByteString
serialize insts = do
    ver <- getFormatVersionIO
    return $ serializeWith ver insts

serializeProgramWith :: Word8 -> Map.Map String Value -> [Instruction] -> [BinaryImport] -> LBS.ByteString
serializeProgramWith ver env insts imports = runPut $ putProgramWith ver (BytecodeProgram env insts imports)

serializeProgram :: Map.Map String Value -> [Instruction] -> [BinaryImport] -> IO LBS.ByteString
serializeProgram env insts imports = do
    ver <- getFormatVersionIO
    return $ serializeProgramWith ver env insts imports

writeBytecode :: FilePath -> Map.Map String Value -> [Instruction] -> [BinaryImport] -> IO ()
writeBytecode path env insts imports = do
    bs <- serializeProgram env insts imports
    LBS.writeFile path bs

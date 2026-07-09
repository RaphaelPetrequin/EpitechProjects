{-
-- EPITECH PROJECT, 2025
-- GLaDOS
-- File description:
-- Binary types and constants for bytecode format
-}

module Binary.Types (
    BinaryError (..),
    BinaryImport (..),
    BytecodeProgram (..),
    opPush,
    opPushArg,
    opPushVar,
    opSetVar,
    opCall,
    opCallFunc,
    opRet,
    opJumpIfFalse,
    opJump,
    opPrint,
    opIndex,
    opBuildList,
    opGetLen,
    opToString,
    opMalloc,
    opFree,
    opMemRead,
    opMemWrite,
    opMemSize,
    tagInt,
    tagFloat,
    tagBool,
    tagChar,
    tagString,
    tagList,
    tagFunc,
    tagOp,
    tagNothing,
    tagPointer,
    tagImportSpecific,
    tagImportAll,
    opCodeAdd,
    opCodeSub,
    opCodeMul,
    opCodeDiv,
    opCodeMod,
    opCodeEq,
    opCodeNotEq,
    opCodeLess,
    opCodeLessEq,
    opCodeGreater,
    opCodeGreaterEq,
    opCodeAnd,
    opCodeOr,
    opCodeNot,
    magicNumber,
    defaultFormatVersion,
    getFormatVersionIO,
    formatVersionResult,
) where

import qualified Data.ByteString as BS
import qualified Data.Map.Strict as Map
import           Data.Word       (Word8)
import           Version         (ReleaseInfo, getFormatVersion, getMagicNumber,
                                  loadReleaseInfo)
import           VM.Type         (Instruction, Value)

magicNumber :: BS.ByteString
magicNumber = getMagicNumber

defaultFormatVersion :: Word8
defaultFormatVersion = 1

getFormatVersionIO :: IO Word8
getFormatVersionIO = formatVersionResult <$> loadReleaseInfo

formatVersionResult :: Either String ReleaseInfo -> Word8
formatVersionResult (Right info) = getFormatVersion info
formatVersionResult (Left _)     = defaultFormatVersion

data BinaryError
    = InvalidMagicNumber
    | UnsupportedVersion Word8
    | CorruptedData String
    | IOError String
    deriving (Eq, Show)

-- | Import declaration stored in bytecode
data BinaryImport
    = -- | Import specific functions from file
      BISpecific [String] FilePath
    | -- | Import all functions from file
      BIAll FilePath
    deriving (Eq, Show)

data BytecodeProgram = BytecodeProgram
    { bcFunctions    :: Map.Map String Value
    , bcInstructions :: [Instruction]
    , bcImports      :: [BinaryImport]
    -- ^ Declared imports
    }
    deriving (Eq, Show)

opPush, opPushArg, opPushVar, opSetVar, opCall :: Word8
opCallFunc, opRet, opJumpIfFalse, opJump :: Word8
opPrint, opIndex, opBuildList, opGetLen, opToString :: Word8
opMalloc, opFree, opMemRead, opMemWrite, opMemSize :: Word8
opPush = 0x01
opPushArg = 0x02
opPushVar = 0x03
opSetVar = 0x04
opCall = 0x05
opCallFunc = 0x06
opRet = 0x07
opJumpIfFalse = 0x08
opJump = 0x09
opPrint = 0x0A
opIndex = 0x0B
opBuildList = 0x0C
opGetLen = 0x0D
opToString = 0x0E
opMalloc = 0x0F
opFree = 0x10
opMemRead = 0x11
opMemWrite = 0x12
opMemSize = 0x13

tagInt, tagFloat, tagBool, tagChar, tagString :: Word8
tagList, tagFunc, tagOp, tagNothing, tagPointer :: Word8
tagImportSpecific, tagImportAll :: Word8
tagInt = 0x01
tagFloat = 0x02
tagBool = 0x03
tagChar = 0x04
tagString = 0x05
tagList = 0x06
tagFunc = 0x07
tagOp = 0x08
tagNothing = 0x09
tagPointer = 0x0A
tagImportSpecific = 0x10
tagImportAll = 0x11

opCodeAdd, opCodeSub, opCodeMul, opCodeDiv, opCodeMod :: Word8
opCodeEq, opCodeNotEq, opCodeLess, opCodeLessEq :: Word8
opCodeGreater, opCodeGreaterEq, opCodeAnd, opCodeOr, opCodeNot :: Word8
opCodeAdd = 0x01
opCodeSub = 0x02
opCodeMul = 0x03
opCodeDiv = 0x04
opCodeMod = 0x05
opCodeEq = 0x06
opCodeNotEq = 0x07
opCodeLess = 0x08
opCodeLessEq = 0x09
opCodeGreater = 0x0A
opCodeGreaterEq = 0x0B
opCodeAnd = 0x0C
opCodeOr = 0x0D
opCodeNot = 0x0E

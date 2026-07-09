{-
-- EPITECH PROJECT, 2025
-- GLaDOS
-- File description:
-- Binary serialization/deserialization for bytecode (main module)
-}

module Binary.Binary (
    serialize,
    serializeProgram,
    serializeWith,
    serializeProgramWith,
    writeBytecode,
    deserialize,
    deserializeProgram,
    readBytecode,
    BytecodeProgram (..),
    BinaryError (..),
    BinaryImport (..),
    magicNumber,
    getFormatVersionIO,
    defaultFormatVersion,
) where

import           Binary.Deserialize (deserialize, deserializeProgram,
                                     readBytecode)
import           Binary.Serialize   (serialize, serializeProgram,
                                     serializeProgramWith, serializeWith,
                                     writeBytecode)
import           Binary.Types       (BinaryError (..), BinaryImport (..),
                                     BytecodeProgram (..), defaultFormatVersion,
                                     getFormatVersionIO, magicNumber)

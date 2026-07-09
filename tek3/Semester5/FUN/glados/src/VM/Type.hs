{-
-- EPITECH PROJECT, 2025
-- GLaDOS
-- File description:
-- VM Type
-}

module VM.Type (
    Value (..),
    Instruction (..),
    Operator (..),
    Stack,
    Insts,
    Args,
    Environment,
    RuntimeString (..),
    RuntimeList (..),
    Pointer (..),
) where

import qualified Data.Map.Strict as Map
import           Memory.Types    (Pointer (..))

data RuntimeString = RuntimeString
    { rsContent :: String
    , rsLength  :: Int
    }
    deriving (Eq)

instance Show RuntimeString where
    show (RuntimeString content _) = show content

data RuntimeList = RuntimeList
    { rlItems  :: [Value]
    , rlLength :: Int
    }
    deriving (Eq)

instance Show RuntimeList where
    show (RuntimeList values _) = show values

instance Show Value where
    show (VInt n)            = "VInt " ++ showSigned n
    show (VFloat d)          = "VFloat " ++ showSigned d
    show (VBool b)           = "VBool " ++ show b
    show (VChar c)           = "VChar " ++ show c
    show (VString str)       = "VString " ++ show str
    show (VList values)      = "VList " ++ show values
    show (VFunc params body) = "VFunc " ++ show params ++ " " ++ show body
    show (VOp op)            = "VOp " ++ show op
    show (VPointer ptr)      = "VPointer " ++ show ptr
    show VNothing            = "VNothing"

data Value
    = VInt Int
    | VFloat Double
    | VBool Bool
    | VChar Char
    | VString RuntimeString
    | VList RuntimeList
    | VFunc [String] [Instruction]
    | VOp Operator
    | VPointer Pointer
    | VNothing
    deriving (Eq)

data Instruction
    = IPush Value
    | IPushArg Int
    | IPushVar String
    | ISetVar String
    | ICall
    | ICallFunc String
    | IRet
    | IJumpIfFalse Int
    | IJump Int
    | IPrint
    | IIndex
    | IBuildList Int
    | IGetLen
    | IToString
    | IMalloc
    | IFree
    | IMemRead
    | IMemWrite
    | IMemSize
    | IDebugLoc Int -- Source line number for debugging
    deriving (Eq)

instance Show Instruction where
    show (IPush value)         = "IPush (" ++ show value ++ ")"
    show (IPushArg idx)        = "IPushArg " ++ showSigned idx
    show (IPushVar name)       = "IPushVar " ++ show name
    show (ISetVar name)        = "ISetVar " ++ show name
    show ICall                 = "ICall"
    show (ICallFunc name)      = "ICallFunc " ++ show name
    show IRet                  = "IRet"
    show (IJumpIfFalse offset) = "IJumpIfFalse " ++ showSigned offset
    show (IJump offset)        = "IJump " ++ showSigned offset
    show IPrint                = "IPrint"
    show IIndex                = "IIndex"
    show (IBuildList size)     = "IBuildList " ++ showSigned size
    show IGetLen               = "IGetLen"
    show IToString             = "IToString"
    show IMalloc               = "IMalloc"
    show IFree                 = "IFree"
    show IMemRead              = "IMemRead"
    show IMemWrite             = "IMemWrite"
    show IMemSize              = "IMemSize"
    show (IDebugLoc line)      = "IDebugLoc " ++ showSigned line

data Operator
    = OAdd
    | OSub
    | OMul
    | ODiv
    | OMod
    | OEq
    | ONotEq
    | OLess
    | OLessEq
    | OGreater
    | OGreaterEq
    | OAnd
    | OOr
    | ONot
    deriving (Eq)

instance Show Operator where
    show OAdd       = "OAdd"
    show OSub       = "OSub"
    show OMul       = "OMul"
    show ODiv       = "ODiv"
    show OMod       = "OMod"
    show OEq        = "OEq"
    show ONotEq     = "ONotEq"
    show OLess      = "OLess"
    show OLessEq    = "OLessEq"
    show OGreater   = "OGreater"
    show OGreaterEq = "OGreaterEq"
    show OAnd       = "OAnd"
    show OOr        = "OOr"
    show ONot       = "ONot"

showSigned :: (Ord a, Num a, Show a) => a -> String
showSigned x
    | x < 0 = "(" ++ show x ++ ")"
    | otherwise = show x

type Stack = [Value]
type Insts = [Instruction]
type Args = [Value]
type Environment = Map.Map String Value

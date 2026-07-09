{-
-- EPITECH PROJECT, 2025
-- GLaDOS
-- File description:
-- Memory management types
-}

module Memory.Types (
    Pointer (..),
    MemoryBlock (..),
    Heap (..),
    MemoryError (..),
    Address,
    Size,
    emptyHeap,
    nullPtr,
    isNullPtr,
) where

import qualified Data.Map.Strict as Map

type Address = Int
type Size = Int

newtype Pointer = Pointer {ptrAddress :: Address}

instance Eq Pointer where
    Pointer a == Pointer b = a == b

instance Ord Pointer where
    compare (Pointer a) (Pointer b) = compare a b

instance Show Pointer where
    show (Pointer 0)    = "null"
    show (Pointer addr) = "ptr@" ++ show addr

data MemoryBlock = MemoryBlock
    { mbSize  :: Size
    , mbData  :: [Int]
    , mbFreed :: Bool
    }

instance Eq MemoryBlock where
    MemoryBlock s1 d1 f1 == MemoryBlock s2 d2 f2 =
        s1 == s2 && d1 == d2 && f1 == f2

instance Show MemoryBlock where
    show (MemoryBlock size dat freed) =
        "MemoryBlock { size = "
            ++ show size
            ++ ", data = "
            ++ show dat
            ++ ", freed = "
            ++ show freed
            ++ " }"

data Heap = Heap
    { heapBlocks   :: Map.Map Address MemoryBlock
    , heapNextAddr :: Address
    }

instance Eq Heap where
    Heap blocksA nextA == Heap blocksB nextB =
        blocksA == blocksB && nextA == nextB

instance Show Heap where
    show (Heap blocks nextAddr) =
        "Heap { heapBlocks = "
            ++ show blocks
            ++ ", heapNextAddr = "
            ++ show nextAddr
            ++ " }"

data MemoryError
    = NullPointerAccess
    | InvalidPointer Address
    | DoubleFree Address
    | OutOfBounds Address Int
    | AllocationFailed Size
    | UseAfterFree Address

instance Eq MemoryError where
    NullPointerAccess == NullPointerAccess = True
    InvalidPointer a == InvalidPointer b = a == b
    DoubleFree a == DoubleFree b = a == b
    OutOfBounds addr idx == OutOfBounds addr' idx' = addr == addr' && idx == idx'
    AllocationFailed s == AllocationFailed s' = s == s'
    UseAfterFree a == UseAfterFree b = a == b
    _ == _ = False

instance Show MemoryError where
    show NullPointerAccess = "null pointer access"
    show (InvalidPointer addr) = "invalid pointer: " ++ show addr
    show (DoubleFree addr) = "double free: " ++ show addr
    show (OutOfBounds addr idx) = "out of bounds access at " ++ show addr ++ "[" ++ show idx ++ "]"
    show (AllocationFailed size) = "allocation failed for size " ++ show size
    show (UseAfterFree addr) = "use after free: " ++ show addr

emptyHeap :: Heap
emptyHeap = Heap Map.empty 1

nullPtr :: Pointer
nullPtr = Pointer 0

isNullPtr :: Pointer -> Bool
isNullPtr (Pointer 0) = True
isNullPtr _           = False

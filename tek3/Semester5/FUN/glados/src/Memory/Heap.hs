{-
-- EPITECH PROJECT, 2025
-- GLaDOS
-- File description:
-- Heap operations (malloc, free, read, write)
-}

module Memory.Heap (
    malloc,
    free,
    readMem,
    writeMem,
    readBlock,
    writeBlock,
    isValidPtr,
    getBlockSize,
) where

import qualified Data.Map.Strict as Map
import           Memory.Types

malloc :: Size -> Heap -> Either MemoryError (Pointer, Heap)
malloc size heap
    | size <= 0 = Left $ AllocationFailed size
    | otherwise =
        let addr = heapNextAddr heap
            block = MemoryBlock size (replicate size 0) False
            newBlocks = Map.insert addr block (heapBlocks heap)
            newHeap = heap{heapBlocks = newBlocks, heapNextAddr = addr + size + 1}
         in Right (Pointer addr, newHeap)

free :: Pointer -> Heap -> Either MemoryError Heap
free (Pointer 0) _ = Left NullPointerAccess
free (Pointer addr) heap =
    case Map.lookup addr (heapBlocks heap) of
        Nothing -> Left $ InvalidPointer addr
        Just block
            | mbFreed block -> Left $ DoubleFree addr
            | otherwise ->
                let freedBlock = block{mbFreed = True}
                    newBlocks = Map.insert addr freedBlock (heapBlocks heap)
                 in Right heap{heapBlocks = newBlocks}

readMem :: Pointer -> Int -> Heap -> Either MemoryError Int
readMem (Pointer 0) _ _ = Left NullPointerAccess
readMem (Pointer addr) offset heap =
    case Map.lookup addr (heapBlocks heap) of
        Nothing -> Left $ InvalidPointer addr
        Just block
            | mbFreed block -> Left $ UseAfterFree addr
            | offset < 0 || offset >= mbSize block -> Left $ OutOfBounds addr offset
            | otherwise -> Right $ mbData block !! offset

writeMem :: Pointer -> Int -> Int -> Heap -> Either MemoryError Heap
writeMem (Pointer 0) _ _ _ = Left NullPointerAccess
writeMem (Pointer addr) offset val heap =
    case Map.lookup addr (heapBlocks heap) of
        Nothing -> Left $ InvalidPointer addr
        Just block
            | mbFreed block -> Left $ UseAfterFree addr
            | offset < 0 || offset >= mbSize block -> Left $ OutOfBounds addr offset
            | otherwise ->
                let newData = take offset (mbData block) ++ [val] ++ drop (offset + 1) (mbData block)
                    newBlock = block{mbData = newData}
                    newBlocks = Map.insert addr newBlock (heapBlocks heap)
                 in Right heap{heapBlocks = newBlocks}

readBlock :: Pointer -> Heap -> Either MemoryError [Int]
readBlock (Pointer 0) _ = Left NullPointerAccess
readBlock (Pointer addr) heap =
    case Map.lookup addr (heapBlocks heap) of
        Nothing -> Left $ InvalidPointer addr
        Just block
            | mbFreed block -> Left $ UseAfterFree addr
            | otherwise -> Right $ mbData block

writeBlock :: Pointer -> [Int] -> Heap -> Either MemoryError Heap
writeBlock (Pointer 0) _ _ = Left NullPointerAccess
writeBlock (Pointer addr) vals heap =
    case Map.lookup addr (heapBlocks heap) of
        Nothing -> Left $ InvalidPointer addr
        Just block
            | mbFreed block -> Left $ UseAfterFree addr
            | length vals > mbSize block -> Left $ OutOfBounds addr (length vals)
            | otherwise ->
                let newData = vals ++ drop (length vals) (mbData block)
                    newBlock = block{mbData = newData}
                    newBlocks = Map.insert addr newBlock (heapBlocks heap)
                 in Right heap{heapBlocks = newBlocks}

isValidPtr :: Pointer -> Heap -> Bool
isValidPtr (Pointer 0) _ = False
isValidPtr (Pointer addr) heap =
    case Map.lookup addr (heapBlocks heap) of
        Nothing    -> False
        Just block -> not (mbFreed block)

getBlockSize :: Pointer -> Heap -> Either MemoryError Size
getBlockSize (Pointer 0) _ = Left NullPointerAccess
getBlockSize (Pointer addr) heap =
    case Map.lookup addr (heapBlocks heap) of
        Nothing -> Left $ InvalidPointer addr
        Just block
            | mbFreed block -> Left $ UseAfterFree addr
            | otherwise -> Right $ mbSize block

{-
-- EPITECH PROJECT, 2025
-- GLaDOS
-- File description:
-- Runtime list helpers with cached length
-}

module Util.List (
    mkRuntimeList,
    runtimeListItems,
    runtimeListLength,
    appendRuntimeLists,
) where

import           VM.Type (RuntimeList (..), Value)

mkRuntimeList :: [Value] -> RuntimeList
mkRuntimeList values = RuntimeList values (length values)

runtimeListItems :: RuntimeList -> [Value]
runtimeListItems = rlItems

runtimeListLength :: RuntimeList -> Int
runtimeListLength = rlLength

appendRuntimeLists :: RuntimeList -> RuntimeList -> RuntimeList
appendRuntimeLists (RuntimeList xs lenX) (RuntimeList ys lenY) =
    RuntimeList (xs ++ ys) (lenX + lenY)

{-
-- EPITECH PROJECT, 2025
-- GLaDOS
-- File description:
-- UwUgrind Tracker - Memory event tracking functions
-}

module UwUgrind.Tracker (
    initState,
    trackAlloc,
    trackAllocWithLine,
    trackFree,
    trackFreeWithLine,
    trackRead,
    trackWrite,
    trackError,
) where

import qualified Data.Map.Strict as Map
import           Memory.Types    (Address, MemoryError, Size)
import           UwUgrind.Types

initState :: UwUgrindState
initState =
    UwUgrindState
        { ugAllocations = Map.empty
        , ugEvents = []
        , ugErrors = []
        , ugTotalAllocs = 0
        , ugTotalFrees = 0
        , ugTotalBytes = 0
        , ugCurrentBytes = 0
        , ugPeakBytes = 0
        }

trackAlloc :: Address -> Size -> Int -> UwUgrindState -> UwUgrindState
trackAlloc addr size instIdx = trackAllocWithLine addr size instIdx Nothing

trackAllocWithLine :: Address -> Size -> Int -> Maybe Int -> UwUgrindState -> UwUgrindState
trackAllocWithLine addr size instIdx lineNum st =
    st
        { ugAllocations = Map.insert addr allocInfo (ugAllocations st)
        , ugEvents = ugEvents st ++ [EvAlloc addr size instIdx]
        , ugTotalAllocs = ugTotalAllocs st + 1
        , ugTotalBytes = ugTotalBytes st + size
        , ugCurrentBytes = newCurrent
        , ugPeakBytes = max (ugPeakBytes st) newCurrent
        }
  where
    newCurrent = ugCurrentBytes st + size
    allocInfo =
        AllocationInfo
            { aiAddress = addr
            , aiSize = size
            , aiAllocAt = instIdx
            , aiAllocLine = lineNum
            , aiFreedAt = Nothing
            , aiFreeLine = Nothing
            , aiReadCount = 0
            , aiWriteCount = 0
            }

trackFree :: Address -> Int -> UwUgrindState -> UwUgrindState
trackFree addr instIdx = trackFreeWithLine addr instIdx Nothing

trackFreeWithLine :: Address -> Int -> Maybe Int -> UwUgrindState -> UwUgrindState
trackFreeWithLine addr instIdx lineNum st =
    case Map.lookup addr (ugAllocations st) of
        Nothing -> st
        Just info ->
            st
                { ugAllocations = Map.insert addr info{aiFreedAt = Just instIdx, aiFreeLine = lineNum} (ugAllocations st)
                , ugEvents = ugEvents st ++ [EvFree addr instIdx]
                , ugTotalFrees = ugTotalFrees st + 1
                , ugCurrentBytes = ugCurrentBytes st - aiSize info
                }

trackRead :: Address -> Int -> Int -> UwUgrindState -> UwUgrindState
trackRead addr offset instIdx st =
    case Map.lookup addr (ugAllocations st) of
        Nothing -> st
        Just info ->
            st
                { ugAllocations = Map.insert addr info{aiReadCount = aiReadCount info + 1} (ugAllocations st)
                , ugEvents = ugEvents st ++ [EvRead addr offset instIdx]
                }

trackWrite :: Address -> Int -> Int -> UwUgrindState -> UwUgrindState
trackWrite addr offset instIdx st =
    case Map.lookup addr (ugAllocations st) of
        Nothing -> st
        Just info ->
            st
                { ugAllocations = Map.insert addr info{aiWriteCount = aiWriteCount info + 1} (ugAllocations st)
                , ugEvents = ugEvents st ++ [EvWrite addr offset 0 instIdx]
                }

trackError :: MemoryError -> Int -> UwUgrindState -> UwUgrindState
trackError err instIdx st =
    st
        { ugErrors = ugErrors st ++ [EvError err instIdx]
        }

{-
-- EPITECH PROJECT, 2025
-- GLaDOS
-- File description:
-- UwUgrind Report - Report generation and formatting
-}

module UwUgrind.Report (
    generateReport,
    formatReport,
    formatReportVerbose,
    formatReportShort,
    formatEvents,
) where

import           Data.List       (sortOn)
import qualified Data.Map.Strict as Map
import           Memory.Types    (MemoryError (..))
import           UwUgrind.Types

generateReport :: UwUgrindState -> UwUgrindReport
generateReport st =
    UwUgrindReport
        { rpLeakedBlocks = leakedBlocks
        , rpLeakedBytes = sum $ map aiSize leakedBlocks
        , rpTotalAllocs = ugTotalAllocs st
        , rpTotalFrees = ugTotalFrees st
        , rpTotalBytes = ugTotalBytes st
        , rpPeakBytes = ugPeakBytes st
        , rpErrors = ugErrors st
        , rpDoubleFrees = countErrors isDoubleFree
        , rpUseAfterFree = countErrors isUseAfterFree
        , rpOutOfBounds = countErrors isOutOfBounds
        , rpNullAccess = countErrors isNullAccess
        }
  where
    leakedBlocks = filter (isNothing . aiFreedAt) $ Map.elems (ugAllocations st)
    countErrors p = length $ filter p (ugErrors st)

    isDoubleFree (EvError (DoubleFree _) _) = True
    isDoubleFree _                          = False

    isUseAfterFree (EvError (UseAfterFree _) _) = True
    isUseAfterFree _                            = False

    isOutOfBounds (EvError (OutOfBounds _ _) _) = True
    isOutOfBounds _                             = False

    isNullAccess (EvError NullPointerAccess _) = True
    isNullAccess _                             = False

    isNothing Nothing = True
    isNothing _       = False

formatReport :: UwUgrindReport -> String
formatReport rp =
    unlines $
        filter
            (not . null)
            [ header
            , ""
            , heapSummary
            , ""
            , leakSection
            , errorSection
            , ""
            , summaryLine
            ]
  where
    prefix = "==UwUgrind== "

    header = prefix ++ "Memory Check Report"

    heapSummary =
        unlines
            [ prefix ++ "HEAP SUMMARY:"
            , prefix
                ++ "    total heap usage: "
                ++ show (rpTotalAllocs rp)
                ++ " allocs, "
                ++ show (rpTotalFrees rp)
                ++ " frees, "
                ++ show (rpTotalBytes rp)
                ++ " bytes allocated"
            , prefix ++ "    peak memory usage: " ++ show (rpPeakBytes rp) ++ " bytes"
            ]

    leakSection
        | null (rpLeakedBlocks rp) = prefix ++ "All heap blocks were freed -- no leaks are possible"
        | otherwise =
            unlines $
                [ prefix ++ "LEAK SUMMARY:"
                , prefix
                    ++ "    definitely lost: "
                    ++ show (length $ rpLeakedBlocks rp)
                    ++ " blocks, "
                    ++ show (rpLeakedBytes rp)
                    ++ " bytes"
                , prefix
                , prefix ++ "LEAK DETAILS:"
                ]
                    ++ map (formatLeak prefix) (sortOn aiAllocAt (rpLeakedBlocks rp))

    formatLeak pfx info =
        pfx
            ++ "    "
            ++ show (aiSize info)
            ++ " bytes at ptr@"
            ++ show (aiAddress info)
            ++ " (allocated at "
            ++ locationInfo info
            ++ ", "
            ++ show (aiReadCount info)
            ++ " reads, "
            ++ show (aiWriteCount info)
            ++ " writes)"

    locationInfo info = case aiAllocLine info of
        Just line -> "line " ++ show line
        Nothing   -> "instruction #" ++ show (aiAllocAt info)

    errorSection
        | null (rpErrors rp) = ""
        | otherwise =
            unlines $
                (prefix ++ "ERROR DETAILS:")
                    : map (formatError prefix) (rpErrors rp)

    formatError pfx (EvError err instIdx) =
        pfx ++ "    " ++ formatMemoryError err ++ " at instruction #" ++ show instIdx
    formatError _ _ = ""

    totalErrors = rpDoubleFrees rp + rpUseAfterFree rp + rpOutOfBounds rp + rpNullAccess rp
    totalWarnings = length (rpLeakedBlocks rp)

    summaryLine =
        prefix
            ++ "ERROR SUMMARY: "
            ++ show totalErrors
            ++ " errors, "
            ++ show totalWarnings
            ++ " warnings (memory leaks)"

formatReportVerbose :: UwUgrindState -> UwUgrindReport -> String
formatReportVerbose st rp =
    unlines $
        filter
            (not . null)
            [ header
            , ""
            , heapSummary
            , ""
            , allAllocsSection
            , ""
            , leakSection
            , errorSection
            , ""
            , summaryLine
            ]
  where
    prefix = "==UwUgrind== "

    header = prefix ++ "Memory Check Report (VERBOSE)"

    heapSummary =
        unlines
            [ prefix ++ "HEAP SUMMARY:"
            , prefix
                ++ "    total heap usage: "
                ++ show (rpTotalAllocs rp)
                ++ " allocs, "
                ++ show (rpTotalFrees rp)
                ++ " frees, "
                ++ show (rpTotalBytes rp)
                ++ " bytes allocated"
            , prefix ++ "    peak memory usage: " ++ show (rpPeakBytes rp) ++ " bytes"
            , prefix ++ "    current memory: " ++ show (ugCurrentBytes st) ++ " bytes"
            ]

    allAllocs = sortOn aiAllocAt $ Map.elems (ugAllocations st)

    allAllocsSection =
        unlines $
            (prefix ++ "ALL ALLOCATIONS (" ++ show (length allAllocs) ++ " total):")
                : map (formatAllocVerbose prefix) allAllocs

    formatAllocVerbose pfx info =
        pfx
            ++ "    ["
            ++ status
            ++ "] "
            ++ show (aiSize info)
            ++ " bytes at ptr@"
            ++ show (aiAddress info)
            ++ " ("
            ++ allocLoc info
            ++ freeInfo
            ++ ", R:"
            ++ show (aiReadCount info)
            ++ " W:"
            ++ show (aiWriteCount info)
            ++ ")"
      where
        status = case aiFreedAt info of
            Nothing -> "LEAKED"
            Just _  -> "  OK  "
        allocLoc i = case aiAllocLine i of
            Just line -> "line " ++ show line
            Nothing   -> "instr #" ++ show (aiAllocAt i)
        freeInfo = case (aiFreedAt info, aiFreeLine info) of
            (Nothing, _)        -> ""
            (Just _, Just line) -> ", freed line " ++ show line
            (Just f, Nothing)   -> ", freed #" ++ show f

    leakSection
        | null (rpLeakedBlocks rp) = prefix ++ "All heap blocks were freed -- no leaks are possible"
        | otherwise =
            unlines
                [ prefix ++ "LEAK SUMMARY:"
                , prefix
                    ++ "    definitely lost: "
                    ++ show (length $ rpLeakedBlocks rp)
                    ++ " blocks, "
                    ++ show (rpLeakedBytes rp)
                    ++ " bytes"
                ]

    errorSection
        | null (rpErrors rp) = ""
        | otherwise =
            unlines $
                (prefix ++ "ERROR DETAILS:")
                    : map (formatError prefix) (rpErrors rp)

    formatError pfx (EvError err instIdx) =
        pfx ++ "    " ++ formatMemoryError err ++ " at instruction #" ++ show instIdx
    formatError _ _ = ""

    totalErrors = rpDoubleFrees rp + rpUseAfterFree rp + rpOutOfBounds rp + rpNullAccess rp
    totalWarnings = length (rpLeakedBlocks rp)

    summaryLine =
        prefix
            ++ "ERROR SUMMARY: "
            ++ show totalErrors
            ++ " errors, "
            ++ show totalWarnings
            ++ " warnings (memory leaks)"

formatEvents :: UwUgrindState -> String
formatEvents st =
    unlines $
        [ prefix ++ "MEMORY EVENTS TRACE (" ++ show (length events) ++ " events):"
        , prefix
        ]
            ++ zipWith formatEvent [1 ..] events
  where
    prefix = "==UwUgrind== "
    events = ugEvents st

    formatEvent :: Int -> MemoryEvent -> String
    formatEvent n ev = prefix ++ "    [" ++ pad 4 (show n) ++ "] " ++ formatEventDetail ev

    pad len s = replicate (len - length s) ' ' ++ s

    formatEventDetail (EvAlloc addr size inst) =
        "ALLOC " ++ show size ++ " bytes -> ptr@" ++ show addr ++ " (instr #" ++ show inst ++ ")"
    formatEventDetail (EvFree addr inst) =
        "FREE ptr@" ++ show addr ++ " (instr #" ++ show inst ++ ")"
    formatEventDetail (EvRead addr offset inst) =
        "READ ptr@" ++ show addr ++ "[" ++ show offset ++ "] (instr #" ++ show inst ++ ")"
    formatEventDetail (EvWrite addr offset _ inst) =
        "WRITE ptr@" ++ show addr ++ "[" ++ show offset ++ "] (instr #" ++ show inst ++ ")"
    formatEventDetail (EvError err inst) =
        "ERROR " ++ formatMemoryError err ++ " (instr #" ++ show inst ++ ")"

formatMemoryError :: MemoryError -> String
formatMemoryError (DoubleFree addr) = "Double free of ptr@" ++ show addr
formatMemoryError (UseAfterFree addr) = "Use after free of ptr@" ++ show addr
formatMemoryError (OutOfBounds offset size) =
    "Out of bounds access (offset " ++ show offset ++ ", size " ++ show size ++ ")"
formatMemoryError NullPointerAccess = "Null pointer access"
formatMemoryError (InvalidPointer addr) = "Invalid pointer ptr@" ++ show addr
formatMemoryError (AllocationFailed size) = "Allocation failed (" ++ show size ++ " bytes)"

formatReportShort :: UwUgrindReport -> String
formatReportShort rp =
    unlines
        [ "UwUgrind: "
            ++ show (rpTotalAllocs rp)
            ++ " allocs, "
            ++ show (rpTotalFrees rp)
            ++ " frees"
        , "  Leaked: "
            ++ show (length $ rpLeakedBlocks rp)
            ++ " blocks ("
            ++ show (rpLeakedBytes rp)
            ++ " bytes)"
        , "  Errors: " ++ show totalErrors
        ]
  where
    totalErrors = rpDoubleFrees rp + rpUseAfterFree rp + rpOutOfBounds rp + rpNullAccess rp

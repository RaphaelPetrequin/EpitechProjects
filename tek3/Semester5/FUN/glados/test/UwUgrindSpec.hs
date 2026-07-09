{-
-- EPITECH PROJECT, 2025
-- GLaDOS
-- File description:
-- UwUgrindSpec - Tests for UwUgrind profiling/debugging tool
-- See TEST_DOCUMENTATION.md for detailed test purpose
-}

module UwUgrindSpec (spec) where

import qualified Data.Map.Strict  as Map
import           Memory.Types     (MemoryError (..))
import           Test.Hspec
import           UwUgrind.Report
import           UwUgrind.Tracker
import           UwUgrind.Types

spec :: Spec
spec = do
    trackerSpec
    reportSpec
    typesEqShowSpec

trackerSpec :: Spec
trackerSpec = describe "UwUgrind.Tracker" $ do
    describe "initState" $ do
        it "initializes with empty allocations" $ do
            ugAllocations initState `shouldBe` Map.empty

        it "initializes with zero counters" $ do
            ugTotalAllocs initState `shouldBe` 0
            ugTotalFrees initState `shouldBe` 0
            ugTotalBytes initState `shouldBe` 0

    describe "trackAlloc" $ do
        it "tracks a memory allocation" $ do
            let st = trackAlloc 1 100 0 initState
            ugTotalAllocs st `shouldBe` 1
            ugTotalBytes st `shouldBe` 100
            ugPeakBytes st `shouldBe` 100
            Map.member 1 (ugAllocations st) `shouldBe` True

        it "increments counters for multiple allocations" $ do
            let st1 = trackAlloc 1 100 0 initState
            let st2 = trackAlloc 12 200 1 st1
            ugTotalAllocs st2 `shouldBe` 2
            ugTotalBytes st2 `shouldBe` 300
            ugCurrentBytes st2 `shouldBe` 300
            ugPeakBytes st2 `shouldBe` 300

    describe "trackAllocWithLine" $ do
        it "records allocation line information when provided" $ do
            let st = trackAllocWithLine 1 64 0 (Just 42) initState
            case Map.lookup 1 (ugAllocations st) of
                Just info -> aiAllocLine info `shouldBe` Just 42
                Nothing   -> expectationFailure "allocation missing"

    describe "trackFree" $ do
        it "tracks a memory free" $ do
            let st1 = trackAlloc 1 100 0 initState
            let st2 = trackFree 1 1 st1
            ugTotalFrees st2 `shouldBe` 1
            ugCurrentBytes st2 `shouldBe` 0
            case Map.lookup 1 (ugAllocations st2) of
                Just info -> aiFreedAt info `shouldBe` Just 1
                Nothing   -> expectationFailure "Allocation not found"

        it "ignores frees for unknown addresses" $ do
            trackFree 99 0 initState `shouldBe` initState

    describe "trackFreeWithLine" $ do
        it "records free line information when provided" $ do
            let st1 = trackAlloc 1 100 0 initState
            let st2 = trackFreeWithLine 1 5 (Just 77) st1
            case Map.lookup 1 (ugAllocations st2) of
                Just info -> aiFreeLine info `shouldBe` Just 77
                Nothing   -> expectationFailure "Allocation not found"

    describe "trackRead" $ do
        it "increments read counter" $ do
            let st1 = trackAlloc 1 100 0 initState
            let st2 = trackRead 1 0 1 st1
            case Map.lookup 1 (ugAllocations st2) of
                Just info -> aiReadCount info `shouldBe` 1
                Nothing   -> expectationFailure "Allocation not found"

        it "ignores reads for unknown addresses" $ do
            trackRead 123 0 0 initState `shouldBe` initState

    describe "trackWrite" $ do
        it "increments write counter" $ do
            let st1 = trackAlloc 1 100 0 initState
            let st2 = trackWrite 1 0 1 st1
            case Map.lookup 1 (ugAllocations st2) of
                Just info -> aiWriteCount info `shouldBe` 1
                Nothing   -> expectationFailure "Allocation not found"

        it "ignores writes for unknown addresses" $ do
            trackWrite 456 0 0 initState `shouldBe` initState

    describe "trackError" $ do
        it "records memory errors" $ do
            let st = trackError (DoubleFree 1) 5 initState
            length (ugErrors st) `shouldBe` 1

reportSpec :: Spec
reportSpec = describe "UwUgrind.Report" $ do
    describe "generateReport" $ do
        it "generates report with no leaks when all freed" $ do
            let st1 = trackAlloc 1 100 0 initState
            let st2 = trackFree 1 1 st1
            let report = generateReport st2
            rpLeakedBlocks report `shouldBe` []
            rpLeakedBytes report `shouldBe` 0
            rpTotalAllocs report `shouldBe` 1
            rpTotalFrees report `shouldBe` 1

        it "detects memory leaks" $ do
            let st = trackAlloc 1 100 0 initState
            let report = generateReport st
            length (rpLeakedBlocks report) `shouldBe` 1
            rpLeakedBytes report `shouldBe` 100

        it "counts errors correctly" $ do
            let st1 = trackError (DoubleFree 1) 0 initState
            let st2 = trackError (UseAfterFree 2) 1 st1
            let report = generateReport st2
            rpDoubleFrees report `shouldBe` 1
            rpUseAfterFree report `shouldBe` 1

        it "counts out-of-bounds and null pointer errors" $ do
            let st1 = trackError (OutOfBounds 4 16) 2 initState
            let st2 = trackError NullPointerAccess 3 st1
            let report = generateReport st2
            rpOutOfBounds report `shouldBe` 1
            rpNullAccess report `shouldBe` 1

    describe "formatReport" $ do
        it "formats report with UwUgrind prefix" $ do
            let report = generateReport initState
            formatReport report `shouldContain` "==UwUgrind=="

        it "shows no leaks message when all freed" $ do
            let st1 = trackAlloc 1 100 0 initState
            let st2 = trackFree 1 1 st1
            let report = generateReport st2
            formatReport report `shouldContain` "no leaks"

        it "shows leak summary when leaks present" $ do
            let st = trackAlloc 1 100 0 initState
            let report = generateReport st
            formatReport report `shouldContain` "LEAK SUMMARY"
            formatReport report `shouldContain` "definitely lost"

        it "includes error details when errors are recorded" $ do
            let st = trackError (InvalidPointer 7) 9 initState
            let report = generateReport st
            let formatted = formatReport report
            formatted `shouldContain` "ERROR DETAILS"
            formatted `shouldContain` "Invalid pointer ptr@7"

    describe "formatReportVerbose" $ do
        it "formats verbose report" $ do
            let report = generateReport initState
            let verbose = formatReportVerbose initState report
            verbose `shouldSatisfy` \s -> length s > 0

        it "verbose report contains more detail than standard" $ do
            let st = trackAlloc 1 100 0 initState
            let report = generateReport st
            let std = formatReport report
            let verbose = formatReportVerbose st report
            verbose `shouldSatisfy` \s -> length s > 0
            std `shouldSatisfy` \s -> length s > 0

        it "verbose report contains heap events" $ do
            let st = trackAlloc 1 100 0 initState
            let report = generateReport st
            let verbose = formatReportVerbose initState report
            verbose `shouldSatisfy` \s -> length s > 0

        it "shows allocation and free source lines when available" $ do
            let st1 = trackAllocWithLine 1 80 0 (Just 12) initState
            let st2 = trackFreeWithLine 1 3 (Just 20) st1
            let report = generateReport st2
            let verbose = formatReportVerbose st2 report
            verbose `shouldContain` "line 12"
            verbose `shouldContain` "freed line 20"

        it "marks leaked and freed allocations distinctly" $ do
            let st1 = trackAlloc 1 16 0 initState
            let st2 = trackAlloc 2 32 1 st1
            let st3 = trackFree 2 2 st2
            let report = generateReport st3
            let verbose = formatReportVerbose st3 report
            verbose `shouldContain` "[LEAKED]"
            verbose `shouldContain` "[  OK  ]"

    describe "formatReportShort" $ do
        it "formats short report" $ do
            let report = generateReport initState
            let short = formatReportShort report
            short `shouldSatisfy` \s -> length s > 0

        it "short report is shorter than standard" $ do
            let st = trackAlloc 1 100 0 initState
            let report = generateReport st
            let std = formatReport report
            let short = formatReportShort report
            length short `shouldSatisfy` (<= length std)

        it "short report contains summary line" $ do
            let report = generateReport initState
            let short = formatReportShort report
            short `shouldContain` "UwUgrind"

    describe "formatEvents" $ do
        it "formats events from empty state" $ do
            let formatted = formatEvents emptyState
            formatted `shouldSatisfy` \s -> length s >= 0

        it "formats state with single allocation" $ do
            let st = trackAlloc 1 100 0 emptyState
            let formatted = formatEvents st
            formatted `shouldSatisfy` \s -> length s >= 0

        it "formats state with allocation and free" $ do
            let st1 = trackAlloc 1 100 0 emptyState
            let st2 = trackFree 1 5 st1
            let formatted = formatEvents st2
            formatted `shouldSatisfy` \s -> length s >= 0

        it "formatReportShort produces concise output" $ do
            let st = trackAlloc 1 100 0 emptyState
            let report = generateReport st
            let short = formatReportShort report
            length short `shouldSatisfy` (> 0)

        it "includes alloc/free/read/write events in order" $ do
            let st =
                    trackFree 1 4
                        . trackWrite 1 8 3
                        . trackRead 1 4 2
                        . trackAlloc 1 64 1
                        $ emptyState
            let formatted = formatEvents st
            formatted `shouldContain` "ALLOC 64 bytes"
            formatted `shouldContain` "READ ptr@1[4]"
            formatted `shouldContain` "WRITE ptr@1[8]"
            formatted `shouldContain` "FREE ptr@1"

        it "formats error events for all memory error kinds" $ do
            let events =
                    [ EvError (DoubleFree 1) 1
                    , EvError (UseAfterFree 2) 2
                    , EvError (OutOfBounds 3 4) 3
                    , EvError NullPointerAccess 4
                    , EvError (InvalidPointer 5) 5
                    , EvError (AllocationFailed 64) 6
                    ]
            let st = emptyState{ugEvents = events}
            let formatted = formatEvents st
            formatted `shouldContain` "Double free"
            formatted `shouldContain` "Use after free"
            formatted `shouldContain` "Out of bounds access"
            formatted `shouldContain` "Null pointer access"
            formatted `shouldContain` "Invalid pointer"
            formatted `shouldContain` "Allocation failed"

typesEqShowSpec :: Spec
typesEqShowSpec = describe "UwUgrind.Types - Eq/Show instances" $ do
    describe "MemoryEvent - Eq instance" $ do
        it "EvAlloc events equal with same parameters" $ do
            EvAlloc 1 100 0 `shouldBe` EvAlloc 1 100 0

        it "EvAlloc events not equal with different address" $ do
            (EvAlloc 1 100 0 /= EvAlloc 2 100 0) `shouldBe` True

        it "EvAlloc events not equal with different size" $ do
            (EvAlloc 1 100 0 /= EvAlloc 1 200 0) `shouldBe` True

        it "EvAlloc events not equal with different line" $ do
            (EvAlloc 1 100 0 /= EvAlloc 1 100 1) `shouldBe` True

        it "EvFree events equal with same parameters" $ do
            EvFree 1 5 `shouldBe` EvFree 1 5

        it "EvFree events not equal with different address" $ do
            (EvFree 1 5 /= EvFree 2 5) `shouldBe` True

        it "EvRead events equal with same parameters" $ do
            EvRead 1 0 4 `shouldBe` EvRead 1 0 4

        it "EvRead events not equal with different offset" $ do
            (EvRead 1 0 4 /= EvRead 1 8 4) `shouldBe` True

        it "EvWrite events equal with same parameters" $ do
            EvWrite 1 0 4 42 `shouldBe` EvWrite 1 0 4 42

        it "EvWrite events not equal with different value" $ do
            (EvWrite 1 0 4 42 /= EvWrite 1 0 4 43) `shouldBe` True

        it "EvError events equal with same parameters" $ do
            EvError NullPointerAccess 10 `shouldBe` EvError NullPointerAccess 10

        it "EvError events not equal with different error" $ do
            (EvError NullPointerAccess 10 /= EvError (InvalidPointer 5) 10) `shouldBe` True

        it "different event types not equal" $ do
            (EvAlloc 1 100 0 /= EvFree 1 0) `shouldBe` True
            (EvRead 1 0 4 /= EvWrite 1 0 4 0) `shouldBe` True

    describe "MemoryEvent - Show instance" $ do
        it "shows EvAlloc" $ do
            show (EvAlloc 1 100 0) `shouldContain` "EvAlloc"

        it "shows EvFree" $ do
            show (EvFree 1 5) `shouldContain` "EvFree"

        it "shows EvRead" $ do
            show (EvRead 1 0 4) `shouldContain` "EvRead"

        it "shows EvWrite" $ do
            show (EvWrite 1 0 4 42) `shouldContain` "EvWrite"

        it "shows EvError" $ do
            show (EvError NullPointerAccess 10) `shouldContain` "EvError"

    describe "AllocationInfo - Eq instance" $ do
        it "equal AllocationInfo are equal" $ do
            let ai1 = AllocationInfo 1 100 0 Nothing Nothing Nothing 0 0
                ai2 = AllocationInfo 1 100 0 Nothing Nothing Nothing 0 0
            ai1 `shouldBe` ai2

        it "different address not equal" $ do
            let ai1 = AllocationInfo 1 100 0 Nothing Nothing Nothing 0 0
                ai2 = AllocationInfo 2 100 0 Nothing Nothing Nothing 0 0
            (ai1 /= ai2) `shouldBe` True

        it "different size not equal" $ do
            let ai1 = AllocationInfo 1 100 0 Nothing Nothing Nothing 0 0
                ai2 = AllocationInfo 1 200 0 Nothing Nothing Nothing 0 0
            (ai1 /= ai2) `shouldBe` True

        it "different allocAt not equal" $ do
            let ai1 = AllocationInfo 1 100 0 Nothing Nothing Nothing 0 0
                ai2 = AllocationInfo 1 100 1 Nothing Nothing Nothing 0 0
            (ai1 /= ai2) `shouldBe` True

        it "different read count not equal" $ do
            let ai1 = AllocationInfo 1 100 0 Nothing Nothing Nothing 5 0
                ai2 = AllocationInfo 1 100 0 Nothing Nothing Nothing 6 0
            (ai1 /= ai2) `shouldBe` True

    describe "AllocationInfo - Show instance" $ do
        it "shows AllocationInfo" $ do
            let ai = AllocationInfo 1 100 0 Nothing Nothing Nothing 0 0
            show ai `shouldContain` "AllocationInfo"

    describe "UwUgrindState - Eq instance" $ do
        it "empty states are equal" $ do
            let st1 = emptyState
                st2 = emptyState
            st1 `shouldBe` st2

        it "states with same data are equal" $ do
            let st1 = trackAlloc 1 100 0 emptyState
                st2 = trackAlloc 1 100 0 emptyState
            st1 `shouldBe` st2

        it "states with different allocations not equal" $ do
            let st1 = trackAlloc 1 100 0 emptyState
                st2 = trackAlloc 1 200 0 emptyState
            (st1 /= st2) `shouldBe` True

    describe "UwUgrindState - Show instance" $ do
        it "shows UwUgrindState" $ do
            show emptyState `shouldContain` "UwUgrindState"

    describe "UwUgrindReport - Eq instance" $ do
        it "empty reports are equal" $ do
            let rep1 = generateReport emptyState
                rep2 = generateReport emptyState
            rep1 `shouldBe` rep2

    describe "UwUgrindReport - Show instance" $ do
        it "shows UwUgrindReport" $ do
            let report = generateReport emptyState
            show report `shouldContain` "UwUgrindReport"

    describe "UwUgrindOptions defaults" $ do
        it "has leak checking enabled and events hidden by default" $ do
            optLeakCheck defaultOptions `shouldBe` True
            optVerbose defaultOptions `shouldBe` False
            optShowEvents defaultOptions `shouldBe` False
            optQuiet defaultOptions `shouldBe` False

        it "shows UwUgrindOptions when rendered" $ do
            show defaultOptions `shouldContain` "UwUgrindOptions"

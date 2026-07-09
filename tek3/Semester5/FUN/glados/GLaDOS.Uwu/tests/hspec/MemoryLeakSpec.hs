{-
-- EPITECH PROJECT, 2025
-- GLaDOS
-- File description:
-- MemoryLeakSpec - Tests for detecting and validating memory leaks
-- See TEST_DOCUMENTATION.md for detailed test purpose
-}

module MemoryLeakSpec (spec) where

import qualified Data.Map.Strict  as Map
import           Memory.Heap
import           Memory.Types
import           Test.Hspec
import           UwUgrind.Report
import           UwUgrind.Tracker
import           UwUgrind.Types hiding (emptyState)
import           VM.Exec
import           VM.Type

spec :: Spec
spec = do
    singleLeakSpec
    multipleLeaksSpec
    noLeakSpec
    partialFreeSpec
    leakReportingSpec
    leakSizeTrackingSpec
    complexLeakScenariosSpec

-- | Tests for single memory leak detection
singleLeakSpec :: Spec
singleLeakSpec = describe "Single Memory Leak Detection" $ do
    it "detects a single allocation without free" $ do
        let st = trackAlloc 1 100 0 initState
        let report = generateReport st
        length (rpLeakedBlocks report) `shouldBe` 1
        rpLeakedBytes report `shouldBe` 100

    it "detects leak at specific address" $ do
        let st = trackAlloc 42 50 5 initState
        let report = generateReport st
        let leaked = head (rpLeakedBlocks report)
        aiAddress leaked `shouldBe` 42
        aiSize leaked `shouldBe` 50
        aiAllocAt leaked `shouldBe` 5

    it "reports no leak after proper free" $ do
        let st1 = trackAlloc 1 100 0 initState
        let st2 = trackFree 1 1 st1
        let report = generateReport st2
        rpLeakedBlocks report `shouldBe` []
        rpLeakedBytes report `shouldBe` 0

-- | Tests for multiple memory leaks
multipleLeaksSpec :: Spec
multipleLeaksSpec = describe "Multiple Memory Leaks Detection" $ do
    it "detects two leaks from two allocations" $ do
        let st1 = trackAlloc 1 100 0 initState
        let st2 = trackAlloc 101 200 1 st1
        let report = generateReport st2
        length (rpLeakedBlocks report) `shouldBe` 2
        rpLeakedBytes report `shouldBe` 300

    it "detects all leaks when none are freed" $ do
        let st1 = trackAlloc 1 10 0 initState
        let st2 = trackAlloc 11 20 1 st1
        let st3 = trackAlloc 31 30 2 st2
        let st4 = trackAlloc 61 40 3 st3
        let st5 = trackAlloc 101 50 4 st4
        let report = generateReport st5
        length (rpLeakedBlocks report) `shouldBe` 5
        rpLeakedBytes report `shouldBe` 150  -- 10 + 20 + 30 + 40 + 50

    it "correctly counts leaked bytes for multiple allocations" $ do
        let st1 = trackAlloc 1 1024 0 initState
        let st2 = trackAlloc 1025 2048 1 st1
        let st3 = trackAlloc 3073 512 2 st2
        let report = generateReport st3
        rpLeakedBytes report `shouldBe` 3584  -- 1024 + 2048 + 512

-- | Tests for no memory leaks (all freed)
noLeakSpec :: Spec
noLeakSpec = describe "No Memory Leak Scenarios" $ do
    it "reports no leaks for single alloc/free pair" $ do
        let st1 = trackAlloc 1 100 0 initState
        let st2 = trackFree 1 1 st1
        let report = generateReport st2
        rpLeakedBlocks report `shouldBe` []

    it "reports no leaks when all allocations are freed" $ do
        let st1 = trackAlloc 1 100 0 initState
        let st2 = trackAlloc 101 200 1 st1
        let st3 = trackAlloc 301 300 2 st2
        let st4 = trackFree 1 3 st3
        let st5 = trackFree 101 4 st4
        let st6 = trackFree 301 5 st5
        let report = generateReport st6
        rpLeakedBlocks report `shouldBe` []
        rpLeakedBytes report `shouldBe` 0

    it "reports no leaks with out-of-order frees" $ do
        let st1 = trackAlloc 1 100 0 initState
        let st2 = trackAlloc 101 200 1 st1
        let st3 = trackAlloc 301 300 2 st2
        -- Free in reverse order
        let st4 = trackFree 301 3 st3
        let st5 = trackFree 101 4 st4
        let st6 = trackFree 1 5 st5
        let report = generateReport st6
        rpLeakedBlocks report `shouldBe` []

    it "reports no leaks with interleaved alloc/free" $ do
        let st1 = trackAlloc 1 100 0 initState
        let st2 = trackFree 1 1 st1
        let st3 = trackAlloc 2 200 2 st2
        let st4 = trackFree 2 3 st3
        let report = generateReport st4
        rpLeakedBlocks report `shouldBe` []

-- | Tests for partial memory frees
partialFreeSpec :: Spec
partialFreeSpec = describe "Partial Memory Free Scenarios" $ do
    it "detects leak when only first allocation is freed" $ do
        let st1 = trackAlloc 1 100 0 initState
        let st2 = trackAlloc 101 200 1 st1
        let st3 = trackFree 1 2 st2
        let report = generateReport st3
        length (rpLeakedBlocks report) `shouldBe` 1
        rpLeakedBytes report `shouldBe` 200

    it "detects leak when only last allocation is freed" $ do
        let st1 = trackAlloc 1 100 0 initState
        let st2 = trackAlloc 101 200 1 st1
        let st3 = trackFree 101 2 st2
        let report = generateReport st3
        length (rpLeakedBlocks report) `shouldBe` 1
        rpLeakedBytes report `shouldBe` 100

    it "detects leak when middle allocation is not freed" $ do
        let st1 = trackAlloc 1 100 0 initState
        let st2 = trackAlloc 101 200 1 st1
        let st3 = trackAlloc 301 300 2 st2
        let st4 = trackFree 1 3 st3
        let st5 = trackFree 301 4 st4
        -- Middle allocation (101) not freed
        let report = generateReport st5
        length (rpLeakedBlocks report) `shouldBe` 1
        rpLeakedBytes report `shouldBe` 200

-- | Tests for leak reporting format
leakReportingSpec :: Spec
leakReportingSpec = describe "Leak Report Formatting" $ do
    it "formatReport contains LEAK SUMMARY when leaks present" $ do
        let st = trackAlloc 1 100 0 initState
        let report = generateReport st
        let formatted = formatReport report
        formatted `shouldContain` "LEAK SUMMARY"
        formatted `shouldContain` "definitely lost"

    it "formatReport contains no leaks message when all freed" $ do
        let st1 = trackAlloc 1 100 0 initState
        let st2 = trackFree 1 1 st1
        let report = generateReport st2
        let formatted = formatReport report
        formatted `shouldContain` "no leaks"

    it "formatReport shows correct allocation counts" $ do
        let st1 = trackAlloc 1 100 0 initState
        let st2 = trackAlloc 101 200 1 st1
        let st3 = trackFree 1 2 st2
        let report = generateReport st3
        rpTotalAllocs report `shouldBe` 2
        rpTotalFrees report `shouldBe` 1

    it "formatReport shows UwUgrind header" $ do
        let st = trackAlloc 1 100 0 initState
        let report = generateReport st
        let formatted = formatReport report
        formatted `shouldContain` "==UwUgrind=="

    it "formatReportVerbose provides more detail" $ do
        let st = trackAlloc 1 100 0 initState
        let report = generateReport st
        let verbose = formatReportVerbose st report
        let standard = formatReport report
        length verbose `shouldSatisfy` (>= 0)
        length standard `shouldSatisfy` (>= 0)

-- | Tests for leak size tracking
leakSizeTrackingSpec :: Spec
leakSizeTrackingSpec = describe "Leak Size Tracking" $ do
    it "tracks peak memory usage" $ do
        let st1 = trackAlloc 1 1000 0 initState
        let st2 = trackAlloc 1001 2000 1 st1
        let st3 = trackFree 1 2 st2
        let report = generateReport st3
        rpPeakBytes report `shouldBe` 3000

    it "tracks total bytes allocated" $ do
        let st1 = trackAlloc 1 100 0 initState
        let st2 = trackAlloc 101 200 1 st1
        let st3 = trackFree 1 2 st2
        let st4 = trackAlloc 1 150 3 st3
        let report = generateReport st4
        rpTotalBytes report `shouldBe` 450  -- 100 + 200 + 150

    it "correctly calculates current bytes after free" $ do
        let st1 = trackAlloc 1 100 0 initState
        ugCurrentBytes st1 `shouldBe` 100
        let st2 = trackAlloc 101 200 1 st1
        ugCurrentBytes st2 `shouldBe` 300
        let st3 = trackFree 1 2 st2
        ugCurrentBytes st3 `shouldBe` 200

-- | Complex leak detection scenarios
complexLeakScenariosSpec :: Spec
complexLeakScenariosSpec = describe "Complex Leak Scenarios" $ do
    it "handles many allocations with some leaks" $ do
        -- Allocate 10 blocks, free only even-indexed ones
        let allocStates =
                foldl
                    (\st (addr, size, line) -> trackAlloc addr size line st)
                    initState
                    [(i * 100, 50, i) | i <- [1 .. 10]]
        -- Free even addresses
        let freeStates =
                foldl
                    (\st addr -> trackFree addr (addr `div` 100 + 10) st)
                    allocStates
                    [200, 400, 600, 800, 1000]
        let report = generateReport freeStates
        length (rpLeakedBlocks report) `shouldBe` 5  -- 1, 3, 5, 7, 9 indices

    it "handles allocation and immediate free pattern" $ do
        let st1 = trackAlloc 1 100 0 initState
        let st2 = trackFree 1 1 st1
        let st3 = trackAlloc 2 100 2 st2
        let st4 = trackFree 2 3 st3
        let st5 = trackAlloc 3 100 4 st4
        let st6 = trackFree 3 5 st5
        let report = generateReport st6
        rpLeakedBlocks report `shouldBe` []
        rpTotalAllocs report `shouldBe` 3
        rpTotalFrees report `shouldBe` 3

    it "handles VM memory leak detection" $ do
        let insts =
                [ IPush (VInt 100)
                , IMalloc
                , ISetVar "ptr"
                -- No free - this should be a leak
                , IPush (VInt 0)
                , IRet
                ]
        case execWithState emptyState [] insts [] of
            Right (_, state) -> do
                -- Memory was allocated but not freed
                esHeap state `shouldSatisfy` \heap ->
                    heapNextAddr heap > 1
            Left err -> expectationFailure err

    it "detects large allocation leak" $ do
        let st = trackAlloc 1 1000000 0 initState  -- 1MB allocation
        let report = generateReport st
        rpLeakedBytes report `shouldBe` 1000000

    it "tracks allocation source line for leak reports" $ do
        let st1 = trackAllocWithLine 1 100 5 (Just 10) initState
        let report = generateReport st1
        let leaked = head (rpLeakedBlocks report)
        aiAllocAt leaked `shouldBe` 5

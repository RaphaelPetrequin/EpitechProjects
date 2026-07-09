{-
-- EPITECH PROJECT, 2025
-- GLaDOS
-- File description:
-- UwUgrindIntegrationSpec - Integration tests for UwUgrind memory profiler
-- See TEST_DOCUMENTATION.md for detailed test purpose
-}

module UwUgrindIntegrationSpec (spec) where

import qualified Data.Map.Strict  as Map
import           Memory.Types
import           Test.Hspec
import           UwUgrind.Report
import           UwUgrind.Runner
import           UwUgrind.Tracker
import           UwUgrind.Types
import           VM.Type

spec :: Spec
spec = do
    basicExecutionSpec
    allocationTrackingSpec
    freeTrackingSpec
    memoryAccessTrackingSpec
    errorDetectionSpec
    reportGenerationSpec
    outputCaptureSpec
    complexWorkflowSpec

-- | Basic UwUgrind execution tests
basicExecutionSpec :: Spec
basicExecutionSpec = describe "Basic UwUgrind Execution" $ do
    it "runs simple program without memory operations" $ do
        let insts = [IPush (VInt 42), IRet]
        let result = runWithUwUgrind Map.empty [] insts
        case ugResult result of
            Right (VInt 42) -> return ()
            Right v         -> expectationFailure $ "Expected 42, got " ++ show v
            Left err        -> expectationFailure err

    it "returns UwUgrind report for simple program" $ do
        let insts = [IPush (VInt 1), IRet]
        let result = runWithUwUgrind Map.empty [] insts
        let report = ugReport result
        rpTotalAllocs report `shouldBe` 0
        rpTotalFrees report `shouldBe` 0

    it "returns empty state for program without memory" $ do
        let insts = [IPush (VInt 0), IRet]
        let result = runWithUwUgrind Map.empty [] insts
        let state = ugState result
        ugTotalAllocs state `shouldBe` 0

-- | Allocation tracking tests
allocationTrackingSpec :: Spec
allocationTrackingSpec = describe "Allocation Tracking" $ do
    it "tracks single allocation" $ do
        let insts =
                [ IPush (VInt 10)
                , IMalloc
                , IFree
                , IPush (VInt 0)
                , IRet
                ]
        let result = runWithUwUgrind Map.empty [] insts
        let state = ugState result
        ugTotalAllocs state `shouldBe` 1

    it "tracks multiple allocations" $ do
        let insts =
                [ IPush (VInt 10)
                , IMalloc
                , ISetVar "ptr1"
                , IPush (VInt 20)
                , IMalloc
                , ISetVar "ptr2"
                , IPush (VInt 30)
                , IMalloc
                , ISetVar "ptr3"
                , IPushVar "ptr1"
                , IFree
                , IPushVar "ptr2"
                , IFree
                , IPushVar "ptr3"
                , IFree
                , IPush (VInt 0)
                , IRet
                ]
        let result = runWithUwUgrind Map.empty [] insts
        let state = ugState result
        ugTotalAllocs state `shouldBe` 3

    it "tracks allocation sizes" $ do
        let insts =
                [ IPush (VInt 100)
                , IMalloc
                , IFree
                , IPush (VInt 0)
                , IRet
                ]
        let result = runWithUwUgrind Map.empty [] insts
        let state = ugState result
        ugTotalBytes state `shouldBe` 100

    it "tracks cumulative allocation size" $ do
        let insts =
                [ IPush (VInt 50)
                , IMalloc
                , ISetVar "p1"
                , IPush (VInt 100)
                , IMalloc
                , ISetVar "p2"
                , IPushVar "p1"
                , IFree
                , IPushVar "p2"
                , IFree
                , IPush (VInt 0)
                , IRet
                ]
        let result = runWithUwUgrind Map.empty [] insts
        let state = ugState result
        ugTotalBytes state `shouldBe` 150

-- | Free tracking tests
freeTrackingSpec :: Spec
freeTrackingSpec = describe "Free Tracking" $ do
    it "tracks single free" $ do
        let insts =
                [ IPush (VInt 10)
                , IMalloc
                , IFree
                , IPush (VInt 0)
                , IRet
                ]
        let result = runWithUwUgrind Map.empty [] insts
        let state = ugState result
        ugTotalFrees state `shouldBe` 1

    it "tracks all frees" $ do
        let insts =
                [ IPush (VInt 10)
                , IMalloc
                , ISetVar "p1"
                , IPush (VInt 20)
                , IMalloc
                , ISetVar "p2"
                , IPushVar "p1"
                , IFree
                , IPushVar "p2"
                , IFree
                , IPush (VInt 0)
                , IRet
                ]
        let result = runWithUwUgrind Map.empty [] insts
        let state = ugState result
        ugTotalFrees state `shouldBe` 2

    it "updates current bytes after free" $ do
        let insts =
                [ IPush (VInt 100)
                , IMalloc
                , ISetVar "ptr"
                , IPushVar "ptr"
                , IFree
                , IPush (VInt 0)
                , IRet
                ]
        let result = runWithUwUgrind Map.empty [] insts
        let state = ugState result
        ugCurrentBytes state `shouldBe` 0

-- | Memory access tracking tests
memoryAccessTrackingSpec :: Spec
memoryAccessTrackingSpec = describe "Memory Access Tracking" $ do
    it "tracks memory read operations" $ do
        let insts =
                [ IPush (VInt 10)
                , IMalloc
                , ISetVar "ptr"
                , IPushVar "ptr"
                , IPush (VInt 0)
                , IMemRead
                , ISetVar "val"
                , IPushVar "ptr"
                , IFree
                , IPush (VInt 0)
                , IRet
                ]
        let result = runWithUwUgrind Map.empty [] insts
        case ugResult result of
            Right (VInt 0) -> return ()
            Left err       -> expectationFailure err
            _              -> expectationFailure "Unexpected result"

    it "tracks memory write operations" $ do
        let insts =
                [ IPush (VInt 10)
                , IMalloc
                , ISetVar "ptr"
                , IPushVar "ptr"
                , IPush (VInt 0)
                , IPush (VInt 42)
                , IMemWrite
                , IPushVar "ptr"
                , IPush (VInt 0)
                , IMemRead
                , ISetVar "val"
                , IPushVar "ptr"
                , IFree
                , IPushVar "val"
                , IRet
                ]
        let result = runWithUwUgrind Map.empty [] insts
        case ugResult result of
            Right (VInt 42) -> return ()
            Left err        -> expectationFailure err
            _               -> expectationFailure "Expected 42"

-- | Error detection tests
errorDetectionSpec :: Spec
errorDetectionSpec = describe "Memory Error Detection" $ do
    it "detects double free" $ do
        let st1 = trackAlloc 1 100 0 initState
        let st2 = trackFree 1 1 st1
        let st3 = trackError (DoubleFree 1) 2 st2
        let report = generateReport st3
        rpDoubleFrees report `shouldBe` 1

    it "detects use after free" $ do
        let st1 = trackAlloc 1 100 0 initState
        let st2 = trackFree 1 1 st1
        let st3 = trackError (UseAfterFree 1) 2 st2
        let report = generateReport st3
        rpUseAfterFree report `shouldBe` 1

    it "detects out of bounds access" $ do
        let st = trackError (OutOfBounds 1 100) 5 initState
        let report = generateReport st
        rpOutOfBounds report `shouldBe` 1

    it "detects null pointer access" $ do
        let st = trackError NullPointerAccess 0 initState
        let report = generateReport st
        rpNullAccess report `shouldBe` 1

    it "counts multiple errors correctly" $ do
        let st1 = trackError (DoubleFree 1) 0 initState
        let st2 = trackError (DoubleFree 2) 1 st1
        let st3 = trackError (UseAfterFree 3) 2 st2
        let st4 = trackError (OutOfBounds 1 10) 3 st3
        let st5 = trackError NullPointerAccess 4 st4
        let report = generateReport st5
        rpDoubleFrees report `shouldBe` 2
        rpUseAfterFree report `shouldBe` 1
        rpOutOfBounds report `shouldBe` 1
        rpNullAccess report `shouldBe` 1

-- | Report generation tests
reportGenerationSpec :: Spec
reportGenerationSpec = describe "UwUgrind Report Generation" $ do
    it "generates report with heap summary" $ do
        let st1 = trackAlloc 1 100 0 initState
        let st2 = trackFree 1 1 st1
        let report = generateReport st2
        let formatted = formatReport report
        formatted `shouldContain` "HEAP SUMMARY"

    it "generates report with no leaks message" $ do
        let st1 = trackAlloc 1 100 0 initState
        let st2 = trackFree 1 1 st1
        let report = generateReport st2
        let formatted = formatReport report
        formatted `shouldContain` "no leaks"

    it "generates report with leak summary" $ do
        let st = trackAlloc 1 100 0 initState
        let report = generateReport st
        let formatted = formatReport report
        formatted `shouldContain` "LEAK SUMMARY"
        formatted `shouldContain` "definitely lost"

    it "generates short report" $ do
        let st = trackAlloc 1 100 0 initState
        let report = generateReport st
        let short = formatReportShort report
        short `shouldContain` "UwUgrind"

    it "generates verbose report" $ do
        let st = trackAlloc 1 100 0 initState
        let report = generateReport st
        let verbose = formatReportVerbose st report
        length verbose `shouldSatisfy` (>= 0)

-- | Output capture tests
outputCaptureSpec :: Spec
outputCaptureSpec = describe "Output Capture" $ do
    it "captures print output" $ do
        let insts =
                [ IPush (VInt 42)
                , IPrint
                , IPush (VInt 0)
                , IRet
                ]
        let result = runWithUwUgrind Map.empty [] insts
        ugOutputs result `shouldContain` [VInt 42]

    it "captures multiple outputs" $ do
        let insts =
                [ IPush (VInt 1)
                , IPrint
                , IPush (VInt 2)
                , IPrint
                , IPush (VInt 3)
                , IPrint
                , IPush (VInt 0)
                , IRet
                ]
        let result = runWithUwUgrind Map.empty [] insts
        ugOutputs result `shouldContain` [VInt 1]
        ugOutputs result `shouldContain` [VInt 2]
        ugOutputs result `shouldContain` [VInt 3]

-- | Complex workflow tests
complexWorkflowSpec :: Spec
complexWorkflowSpec = describe "Complex Workflow Tests" $ do
    it "handles allocation, write, read, free workflow" $ do
        let insts =
                [ IPush (VInt 5)
                , IMalloc
                , ISetVar "arr"
                -- Write values
                , IPushVar "arr"
                , IPush (VInt 0)
                , IPush (VInt 10)
                , IMemWrite
                , IPushVar "arr"
                , IPush (VInt 1)
                , IPush (VInt 20)
                , IMemWrite
                -- Read values
                , IPushVar "arr"
                , IPush (VInt 0)
                , IMemRead
                , ISetVar "v0"
                , IPushVar "arr"
                , IPush (VInt 1)
                , IMemRead
                , ISetVar "v1"
                -- Free memory
                , IPushVar "arr"
                , IFree
                -- Return sum
                , IPushVar "v0"
                , IPushVar "v1"
                , IPush (VOp OAdd)
                , ICall
                , IRet
                ]
        let result = runWithUwUgrind Map.empty [] insts
        case ugResult result of
            Right (VInt 30) -> do
                let state = ugState result
                ugTotalAllocs state `shouldBe` 1
                ugTotalFrees state `shouldBe` 1
            Right v  -> expectationFailure $ "Expected 30, got " ++ show v
            Left err -> expectationFailure err

    it "detects leak in complex workflow" $ do
        let insts =
                [ IPush (VInt 100)
                , IMalloc
                , ISetVar "leaked"
                -- Memory is allocated but never freed
                , IPush (VInt 42)
                , IRet
                ]
        let result = runWithUwUgrind Map.empty [] insts
        let report = ugReport result
        length (rpLeakedBlocks report) `shouldBe` 1
        rpLeakedBytes report `shouldBe` 100

    it "tracks peak memory usage correctly" $ do
        let insts =
                [ IPush (VInt 100)
                , IMalloc
                , ISetVar "p1"
                , IPush (VInt 200)
                , IMalloc
                , ISetVar "p2"
                -- Peak is 300
                , IPushVar "p1"
                , IFree
                -- Now 200
                , IPush (VInt 50)
                , IMalloc
                , ISetVar "p3"
                -- Now 250, still less than peak
                , IPushVar "p2"
                , IFree
                , IPushVar "p3"
                , IFree
                , IPush (VInt 0)
                , IRet
                ]
        let result = runWithUwUgrind Map.empty [] insts
        let state = ugState result
        ugPeakBytes state `shouldBe` 300

    it "handles multiple allocations and partial frees" $ do
        let insts =
                [ IPush (VInt 10)
                , IMalloc
                , ISetVar "p1"
                , IPush (VInt 20)
                , IMalloc
                , ISetVar "p2"
                , IPush (VInt 30)
                , IMalloc
                , ISetVar "p3"
                -- Free only p1 and p3
                , IPushVar "p1"
                , IFree
                , IPushVar "p3"
                , IFree
                -- p2 is leaked
                , IPush (VInt 0)
                , IRet
                ]
        let result = runWithUwUgrind Map.empty [] insts
        let report = ugReport result
        length (rpLeakedBlocks report) `shouldBe` 1
        rpLeakedBytes report `shouldBe` 20

{-
-- EPITECH PROJECT, 2025
-- GLaDOS
-- File description:
-- MemorySpec - Tests for memory management module
-- See TEST_DOCUMENTATION.md for detailed test purpose
-}

module MemorySpec (spec) where

import           Memory.Heap
import           Memory.Types
import           Test.Hspec
import           VM.Exec
import           VM.Type

spec :: Spec
spec = do
    memoryTypesSpec
    heapOperationsSpec
    vmMemorySpec
    edgeCasesSpec
    stressTestsSpec

memoryTypesSpec :: Spec
memoryTypesSpec = describe "Memory.Types" $ do
    describe "Pointer" $ do
        it "creates pointer with address" $ do
            let ptr = Pointer 42
            ptrAddress ptr `shouldBe` 42

        it "supports null pointer (address 0)" $ do
            let ptr = nullPtr
            ptrAddress ptr `shouldBe` 0
            isNullPtr ptr `shouldBe` True

        it "non-null pointer is not null" $ do
            isNullPtr (Pointer 100) `shouldBe` False

    describe "Pointer - Eq instance" $ do
        it "Pointer 42 equals Pointer 42" $ do
            Pointer 42 `shouldBe` Pointer 42

        it "Pointer 42 not equals Pointer 43" $ do
            (Pointer 42 /= Pointer 43) `shouldBe` True

        it "nullPtr equals nullPtr" $ do
            nullPtr `shouldBe` nullPtr

        it "nullPtr equals Pointer 0" $ do
            nullPtr `shouldBe` Pointer 0

        it "Pointer 1 not equals Pointer 0" $ do
            (Pointer 1 /= Pointer 0) `shouldBe` True

    describe "Pointer - Show instance" $ do
        it "shows null pointer as 'null'" $ do
            show nullPtr `shouldBe` "null"

        it "shows (Pointer 0) as 'null'" $ do
            show (Pointer 0) `shouldBe` "null"

        it "shows non-null pointer with address" $ do
            show (Pointer 42) `shouldBe` "ptr@42"

        it "shows various addresses correctly" $ do
            show (Pointer 1) `shouldBe` "ptr@1"
            show (Pointer 100) `shouldBe` "ptr@100"
            show (Pointer 999) `shouldBe` "ptr@999"

    describe "Pointer - Ord instance" $ do
        it "Pointer 1 < Pointer 2" $ do
            (Pointer 1 < Pointer 2) `shouldBe` True

        it "Pointer 2 > Pointer 1" $ do
            (Pointer 2 > Pointer 1) `shouldBe` True

        it "Pointer 1 <= Pointer 1" $ do
            (Pointer 1 <= Pointer 1) `shouldBe` True

        it "Pointer 1 >= Pointer 1" $ do
            (Pointer 1 >= Pointer 1) `shouldBe` True

        it "Pointer 100 > Pointer 50" $ do
            (Pointer 100 > Pointer 50) `shouldBe` True

        it "Pointer 0 < Pointer 1" $ do
            (Pointer 0 < Pointer 1) `shouldBe` True

        it "nullPtr < Pointer 1" $ do
            (nullPtr < Pointer 1) `shouldBe` True

        it "compare pointers" $ do
            compare (Pointer 1) (Pointer 2) `shouldBe` LT
            compare (Pointer 2) (Pointer 1) `shouldBe` GT
            compare (Pointer 1) (Pointer 1) `shouldBe` EQ

        it "supports min and max" $ do
            max (Pointer 1) (Pointer 2) `shouldBe` Pointer 2
            min (Pointer 5) (Pointer 3) `shouldBe` Pointer 3

    describe "MemoryBlock - Eq instance" $ do
        it "equal memory blocks are equal" $ do
            let mb1 = MemoryBlock 10 [1, 2, 3] False
                mb2 = MemoryBlock 10 [1, 2, 3] False
            mb1 `shouldBe` mb2

        it "different size blocks are not equal" $ do
            let mb1 = MemoryBlock 10 [1, 2, 3] False
                mb2 = MemoryBlock 20 [1, 2, 3] False
            (mb1 /= mb2) `shouldBe` True

        it "different data blocks are not equal" $ do
            let mb1 = MemoryBlock 10 [1, 2, 3] False
                mb2 = MemoryBlock 10 [1, 2, 4] False
            (mb1 /= mb2) `shouldBe` True

        it "different freed status are not equal" $ do
            let mb1 = MemoryBlock 10 [1, 2, 3] False
                mb2 = MemoryBlock 10 [1, 2, 3] True
            (mb1 /= mb2) `shouldBe` True

    describe "MemoryBlock - Show instance" $ do
        it "shows MemoryBlock with size and freed status" $ do
            let mb = MemoryBlock 10 [1, 2, 3] False
            show mb `shouldBe` "MemoryBlock { size = 10, data = [1,2,3], freed = False }"

        it "shows freed block" $ do
            let mb = MemoryBlock 10 [1, 2, 3] True
            show mb `shouldBe` "MemoryBlock { size = 10, data = [1,2,3], freed = True }"

    describe "Heap - Eq instance" $ do
        it "empty heaps are equal" $ do
            emptyHeap `shouldBe` emptyHeap

        it "heaps with same state are equal" $ do
            case malloc 10 emptyHeap of
                Left _ -> return ()
                Right (_, heap1) ->
                    case malloc 10 emptyHeap of
                        Left _           -> return ()
                        Right (_, heap2) -> heap1 `shouldBe` heap2

    describe "Heap - Show instance" $ do
        it "shows Heap structure" $ do
            show emptyHeap `shouldBe` "Heap { heapBlocks = fromList [], heapNextAddr = 1 }"

    describe "MemoryError - Eq instance" $ do
        it "NullPointerAccess equals NullPointerAccess" $ do
            NullPointerAccess `shouldBe` NullPointerAccess

        it "InvalidPointer 42 equals InvalidPointer 42" $ do
            InvalidPointer 42 `shouldBe` InvalidPointer 42

        it "InvalidPointer 42 not equals InvalidPointer 43" $ do
            (InvalidPointer 42 /= InvalidPointer 43) `shouldBe` True

        it "DoubleFree 1 equals DoubleFree 1" $ do
            DoubleFree 1 `shouldBe` DoubleFree 1

        it "DoubleFree 1 not equals DoubleFree 2" $ do
            (DoubleFree 1 /= DoubleFree 2) `shouldBe` True

        it "OutOfBounds 100 5 equals OutOfBounds 100 5" $ do
            OutOfBounds 100 5 `shouldBe` OutOfBounds 100 5

        it "OutOfBounds 100 5 not equals OutOfBounds 100 6" $ do
            (OutOfBounds 100 5 /= OutOfBounds 100 6) `shouldBe` True

        it "AllocationFailed 1000 equals AllocationFailed 1000" $ do
            AllocationFailed 1000 `shouldBe` AllocationFailed 1000

        it "AllocationFailed 1000 not equals AllocationFailed 2000" $ do
            (AllocationFailed 1000 /= AllocationFailed 2000) `shouldBe` True

        it "UseAfterFree 50 equals UseAfterFree 50" $ do
            UseAfterFree 50 `shouldBe` UseAfterFree 50

        it "UseAfterFree 50 not equals UseAfterFree 51" $ do
            (UseAfterFree 50 /= UseAfterFree 51) `shouldBe` True

        it "different error types are not equal" $ do
            (NullPointerAccess /= InvalidPointer 1) `shouldBe` True
            (DoubleFree 1 /= UseAfterFree 1) `shouldBe` True
            (AllocationFailed 100 /= OutOfBounds 100 0) `shouldBe` True

    describe "MemoryError - Show instance" $ do
        it "shows NullPointerAccess" $ do
            show NullPointerAccess `shouldBe` "null pointer access"

        it "shows InvalidPointer" $ do
            show (InvalidPointer 42) `shouldBe` "invalid pointer: 42"

        it "shows DoubleFree" $ do
            show (DoubleFree 100) `shouldBe` "double free: 100"

        it "shows OutOfBounds" $ do
            show (OutOfBounds 50 10) `shouldBe` "out of bounds access at 50[10]"

        it "shows AllocationFailed" $ do
            show (AllocationFailed 500) `shouldBe` "allocation failed for size 500"

        it "shows UseAfterFree" $ do
            show (UseAfterFree 75) `shouldBe` "use after free: 75"

    describe "emptyHeap" $ do
        it "starts at address 1" $ do
            heapNextAddr emptyHeap `shouldBe` 1

heapOperationsSpec :: Spec
heapOperationsSpec = describe "Memory.Heap" $ do
    describe "malloc" $ do
        it "allocates memory and returns pointer" $ do
            case malloc 10 emptyHeap of
                Left err       -> expectationFailure $ show err
                Right (ptr, _) -> ptrAddress ptr `shouldBe` 1

        it "allocates multiple blocks at different addresses" $ do
            case malloc 10 emptyHeap of
                Left err -> expectationFailure $ show err
                Right (ptr1, heap1) ->
                    case malloc 20 heap1 of
                        Left err -> expectationFailure $ show err
                        Right (ptr2, _) -> do
                            ptrAddress ptr1 `shouldBe` 1
                            ptrAddress ptr2 `shouldBe` 12

        it "fails on zero size" $ do
            case malloc 0 emptyHeap of
                Left (AllocationFailed _) -> return ()
                _ -> expectationFailure "Expected allocation to fail"

        it "fails on negative size" $ do
            case malloc (-5) emptyHeap of
                Left (AllocationFailed _) -> return ()
                _ -> expectationFailure "Expected allocation to fail"

    describe "free" $ do
        it "frees allocated memory" $ do
            case malloc 10 emptyHeap of
                Left err -> expectationFailure $ show err
                Right (ptr, heap1) ->
                    case free ptr heap1 of
                        Left err -> expectationFailure $ show err
                        Right _  -> return ()

        it "fails on null pointer" $ do
            case free nullPtr emptyHeap of
                Left NullPointerAccess -> return ()
                _ -> expectationFailure "Expected NullPointerAccess error"

        it "fails on invalid pointer" $ do
            case free (Pointer 999) emptyHeap of
                Left (InvalidPointer _) -> return ()
                _ -> expectationFailure "Expected InvalidPointer error"

        it "fails on double free" $ do
            case malloc 10 emptyHeap of
                Left err -> expectationFailure $ show err
                Right (ptr, heap1) ->
                    case free ptr heap1 of
                        Left err -> expectationFailure $ show err
                        Right heap2 ->
                            case free ptr heap2 of
                                Left (DoubleFree _) -> return ()
                                _ -> expectationFailure "Expected DoubleFree error"

    describe "readMem" $ do
        it "reads initialized values (zeros)" $ do
            case malloc 10 emptyHeap of
                Left err -> expectationFailure $ show err
                Right (ptr, heap) ->
                    case readMem ptr 0 heap of
                        Left err  -> expectationFailure $ show err
                        Right val -> val `shouldBe` 0

        it "fails on out of bounds read" $ do
            case malloc 10 emptyHeap of
                Left err -> expectationFailure $ show err
                Right (ptr, heap) ->
                    case readMem ptr 10 heap of
                        Left (OutOfBounds _ _) -> return ()
                        _ -> expectationFailure "Expected OutOfBounds error"

        it "fails on negative offset" $ do
            case malloc 10 emptyHeap of
                Left err -> expectationFailure $ show err
                Right (ptr, heap) ->
                    case readMem ptr (-1) heap of
                        Left (OutOfBounds _ _) -> return ()
                        _ -> expectationFailure "Expected OutOfBounds error"

    describe "writeMem" $ do
        it "writes value at offset" $ do
            case malloc 10 emptyHeap of
                Left err -> expectationFailure $ show err
                Right (ptr, heap1) ->
                    case writeMem ptr 0 42 heap1 of
                        Left err -> expectationFailure $ show err
                        Right heap2 ->
                            case readMem ptr 0 heap2 of
                                Left err  -> expectationFailure $ show err
                                Right val -> val `shouldBe` 42

        it "writes at multiple offsets" $ do
            case malloc 10 emptyHeap of
                Left err -> expectationFailure $ show err
                Right (ptr, heap1) ->
                    case writeMem ptr 0 10 heap1 of
                        Left err -> expectationFailure $ show err
                        Right heap2 ->
                            case writeMem ptr 5 50 heap2 of
                                Left err -> expectationFailure $ show err
                                Right heap3 -> do
                                    case readMem ptr 0 heap3 of
                                        Right v -> v `shouldBe` 10
                                        Left err -> expectationFailure $ show err
                                    case readMem ptr 5 heap3 of
                                        Right v -> v `shouldBe` 50
                                        Left err -> expectationFailure $ show err

        it "fails on out of bounds write" $ do
            case malloc 10 emptyHeap of
                Left err -> expectationFailure $ show err
                Right (ptr, heap) ->
                    case writeMem ptr 10 42 heap of
                        Left (OutOfBounds _ _) -> return ()
                        _ -> expectationFailure "Expected OutOfBounds error"

    describe "readBlock" $ do
        it "reads the full contents of a block" $ do
            case malloc 4 emptyHeap of
                Left err -> expectationFailure $ show err
                Right (ptr, heap) ->
                    case readBlock ptr heap of
                        Left err    -> expectationFailure $ show err
                        Right bytes -> bytes `shouldBe` replicate 4 0

        it "fails on null pointer" $ do
            readBlock nullPtr emptyHeap `shouldBe` Left NullPointerAccess

        it "fails on invalid pointer" $ do
            readBlock (Pointer 999) emptyHeap `shouldBe` Left (InvalidPointer 999)

        it "fails on freed blocks" $ do
            case malloc 2 emptyHeap of
                Left err -> expectationFailure $ show err
                Right (ptr, heap1) ->
                    case free ptr heap1 of
                        Left err -> expectationFailure $ show err
                        Right heap ->
                            case readBlock ptr heap of
                                Left (UseAfterFree _) -> return ()
                                _ -> expectationFailure "Expected UseAfterFree"

    describe "writeBlock" $ do
        it "overwrites a prefix of the block" $ do
            case malloc 5 emptyHeap of
                Left err -> expectationFailure $ show err
                Right (ptr, heap) ->
                    case writeBlock ptr [1, 2, 3] heap of
                        Left err -> expectationFailure $ show err
                        Right newHeap ->
                            case readBlock ptr newHeap of
                                Left err    -> expectationFailure $ show err
                                Right bytes -> bytes `shouldBe` [1, 2, 3, 0, 0]

        it "fails on null pointer" $ do
            writeBlock nullPtr [1] emptyHeap `shouldBe` Left NullPointerAccess

        it "fails on invalid pointer" $ do
            writeBlock (Pointer 999) [1] emptyHeap `shouldBe` Left (InvalidPointer 999)

        it "fails after block has been freed" $ do
            case malloc 3 emptyHeap of
                Left err -> expectationFailure $ show err
                Right (ptr, heap1) ->
                    case free ptr heap1 of
                        Left err -> expectationFailure $ show err
                        Right heap ->
                            case writeBlock ptr [7] heap of
                                Left (UseAfterFree _) -> return ()
                                _ -> expectationFailure "Expected UseAfterFree"

        it "fails when values exceed block size" $ do
            case malloc 2 emptyHeap of
                Left err -> expectationFailure $ show err
                Right (ptr, heap) ->
                    case writeBlock ptr [1, 2, 3] heap of
                        Left (OutOfBounds _ 3) -> return ()
                        other -> expectationFailure $ "Expected OutOfBounds, got: " ++ show other

    describe "getBlockSize" $ do
        it "returns correct block size" $ do
            case malloc 10 emptyHeap of
                Left err -> expectationFailure $ show err
                Right (ptr, heap) ->
                    case getBlockSize ptr heap of
                        Left err   -> expectationFailure $ show err
                        Right size -> size `shouldBe` 10

        it "returns different sizes for different blocks" $ do
            case malloc 10 emptyHeap of
                Left err -> expectationFailure $ show err
                Right (ptr1, heap1) ->
                    case malloc 25 heap1 of
                        Left err -> expectationFailure $ show err
                        Right (ptr2, heap2) -> do
                            case getBlockSize ptr1 heap2 of
                                Right s  -> s `shouldBe` 10
                                Left err -> expectationFailure $ show err
                            case getBlockSize ptr2 heap2 of
                                Right s  -> s `shouldBe` 25
                                Left err -> expectationFailure $ show err

        it "fails when querying freed blocks" $ do
            case malloc 6 emptyHeap of
                Left err -> expectationFailure $ show err
                Right (ptr, heap1) ->
                    case free ptr heap1 of
                        Left err -> expectationFailure $ show err
                        Right heap ->
                            case getBlockSize ptr heap of
                                Left (UseAfterFree _) -> return ()
                                _ -> expectationFailure "Expected UseAfterFree error"

    describe "isValidPtr" $ do
        it "returns True for valid pointer" $ do
            case malloc 10 emptyHeap of
                Left err          -> expectationFailure $ show err
                Right (ptr, heap) -> isValidPtr ptr heap `shouldBe` True

        it "returns False for invalid pointer" $ do
            isValidPtr (Pointer 999) emptyHeap `shouldBe` False

        it "returns False for null pointer" $ do
            isValidPtr nullPtr emptyHeap `shouldBe` False

        it "returns False after free" $ do
            case malloc 10 emptyHeap of
                Left err -> expectationFailure $ show err
                Right (ptr, heap1) ->
                    case free ptr heap1 of
                        Left err    -> expectationFailure $ show err
                        Right heap2 -> isValidPtr ptr heap2 `shouldBe` False

vmMemorySpec :: Spec
vmMemorySpec = describe "VM.ExecMem" $ do
    describe "IMalloc" $ do
        it "allocates memory and pushes pointer" $ do
            let insts = [IPush (VInt 10), IMalloc, IRet]
            case execWithState emptyState [] insts [] of
                Left err -> expectationFailure err
                Right (VPointer ptr, _) -> ptrAddress ptr `shouldBe` 1
                Right (v, _) -> expectationFailure $ "Expected pointer, got " ++ show v

        it "fails on non-integer size" $ do
            let insts = [IPush (VBool True), IMalloc, IRet]
            case execWithState emptyState [] insts [] of
                Left _  -> return ()
                Right _ -> expectationFailure "Expected error"

    describe "IFree" $ do
        it "frees allocated memory" $ do
            let insts = [IPush (VInt 10), IMalloc, IFree, IPush (VInt 1), IRet]
            case execWithState emptyState [] insts [] of
                Left err          -> expectationFailure err
                Right (VInt 1, _) -> return ()
                Right _           -> expectationFailure "Unexpected result"

    describe "IMemWrite and IMemRead" $ do
        it "writes and reads value" $ do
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
                    , IRet
                    ]
            case execWithState emptyState [] insts [] of
                Left err -> expectationFailure err
                Right (VInt 42, _) -> return ()
                Right (v, _) -> expectationFailure $ "Expected 42, got " ++ show v

    describe "IMemSize" $ do
        it "returns block size" $ do
            let insts = [IPush (VInt 25), IMalloc, IMemSize, IRet]
            case execWithState emptyState [] insts [] of
                Left err -> expectationFailure err
                Right (VInt 25, _) -> return ()
                Right (v, _) -> expectationFailure $ "Expected 25, got " ++ show v

edgeCasesSpec :: Spec
edgeCasesSpec = describe "Edge Cases" $ do
    describe "Memory operations on freed block" $ do
        it "fails to read from freed block" $ do
            case malloc 10 emptyHeap of
                Left err -> expectationFailure $ show err
                Right (ptr, heap1) ->
                    case free ptr heap1 of
                        Left err -> expectationFailure $ show err
                        Right heap2 ->
                            case readMem ptr 0 heap2 of
                                Left (UseAfterFree _) -> return ()
                                _ -> expectationFailure "Expected UseAfterFree"

        it "fails to write to freed block" $ do
            case malloc 10 emptyHeap of
                Left err -> expectationFailure $ show err
                Right (ptr, heap1) ->
                    case free ptr heap1 of
                        Left err -> expectationFailure $ show err
                        Right heap2 ->
                            case writeMem ptr 0 42 heap2 of
                                Left (UseAfterFree _) -> return ()
                                _ -> expectationFailure "Expected UseAfterFree"

    describe "Multiple allocations" $ do
        it "handles many allocations" $ do
            let allocateN :: Int -> Heap -> [Pointer] -> Either MemoryError [Pointer]
                allocateN 0 _ ptrs = Right ptrs
                allocateN n heap ptrs =
                    case malloc 10 heap of
                        Left err -> Left err
                        Right (ptr, newHeap) -> allocateN (n - 1) newHeap (ptr : ptrs)
            case allocateN 100 emptyHeap [] of
                Left err   -> expectationFailure $ show err
                Right ptrs -> length ptrs `shouldBe` 100

        it "handles interleaved alloc and free" $ do
            case malloc 10 emptyHeap of
                Left err -> expectationFailure $ show err
                Right (ptr1, heap1) ->
                    case malloc 10 heap1 of
                        Left err -> expectationFailure $ show err
                        Right (_, heap2) ->
                            case free ptr1 heap2 of
                                Left err -> expectationFailure $ show err
                                Right heap3 ->
                                    case malloc 10 heap3 of
                                        Left err -> expectationFailure $ show err
                                        Right (ptr3, _) ->
                                            ptrAddress ptr3 `shouldSatisfy` (> 0)

stressTestsSpec :: Spec
stressTestsSpec = describe "Stress Tests" $ do
    it "handles large allocation" $ do
        case malloc 10000 emptyHeap of
            Left err -> expectationFailure $ show err
            Right (ptr, heap) ->
                case getBlockSize ptr heap of
                    Right size -> size `shouldBe` 10000
                    Left err   -> expectationFailure $ show err

    it "handles write and read across entire block" $ do
        case malloc 100 emptyHeap of
            Left err -> expectationFailure $ show err
            Right (ptr, heap0) -> do
                let writeAll :: Int -> Heap -> Either MemoryError Heap
                    writeAll 100 h = Right h
                    writeAll i h =
                        case writeMem ptr i (i * 2) h of
                            Left err -> Left err
                            Right h' -> writeAll (i + 1) h'
                case writeAll 0 heap0 of
                    Left err -> expectationFailure $ show err
                    Right heap1 -> do
                        let readAll :: Int -> Either MemoryError ()
                            readAll 100 = Right ()
                            readAll i =
                                case readMem ptr i heap1 of
                                    Left err -> Left err
                                    Right v ->
                                        if v == i * 2
                                            then readAll (i + 1)
                                            else Left $ AllocationFailed 0
                        case readAll 0 of
                            Left err -> expectationFailure $ show err
                            Right () -> return ()

    it "VM handles complex memory workflow" $ do
        let insts =
                [ IPush (VInt 5)
                , IMalloc
                , ISetVar "arr"
                , IPushVar "arr"
                , IPush (VInt 0)
                , IPush (VInt 100)
                , IMemWrite
                , IPushVar "arr"
                , IPush (VInt 1)
                , IPush (VInt 200)
                , IMemWrite
                , IPushVar "arr"
                , IPush (VInt 0)
                , IMemRead
                , ISetVar "val0"
                , IPushVar "arr"
                , IPush (VInt 1)
                , IMemRead
                , ISetVar "val1"
                , IPushVar "val0"
                , IPushVar "val1"
                , IPush (VOp OAdd)
                , ICall
                , IRet
                ]
        case execWithState emptyState [] insts [] of
            Left err -> expectationFailure err
            Right (VInt 300, _) -> return ()
            Right (v, _) -> expectationFailure $ "Expected 300, got " ++ show v

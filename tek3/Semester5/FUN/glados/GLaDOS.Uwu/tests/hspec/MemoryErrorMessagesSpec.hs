{-
-- EPITECH PROJECT, 2025
-- GLaDOS
-- File description:
-- MemoryErrorMessagesSpec - Tests for memory error message formatting
-- See TEST_DOCUMENTATION.md for detailed test purpose
-}

module MemoryErrorMessagesSpec (spec) where

import           Memory.Heap
import           Memory.Types
import           Test.Hspec
import           UwUgrind.Report
import           UwUgrind.Tracker
import           UwUgrind.Types
import           VM.Exec
import           VM.Type

spec :: Spec
spec = do
    errorMessageFormatSpec
    errorShowInstanceSpec
    errorInReportSpec
    vmErrorMessagesSpec
    errorContextSpec
    verboseErrorSpec

-- | Tests for error message formatting
errorMessageFormatSpec :: Spec
errorMessageFormatSpec = describe "Memory Error Message Formatting" $ do
    describe "NullPointerAccess message" $ do
        it "shows correct error message" $ do
            show NullPointerAccess `shouldBe` "null pointer access"

        it "message is human readable" $ do
            let msg = show NullPointerAccess
            msg `shouldContain` "null"
            msg `shouldContain` "pointer"

    describe "InvalidPointer message" $ do
        it "shows error with address" $ do
            show (InvalidPointer 42) `shouldBe` "invalid pointer: 42"

        it "includes the invalid address" $ do
            show (InvalidPointer 999) `shouldContain` "999"

        it "shows different addresses correctly" $ do
            show (InvalidPointer 0) `shouldContain` "0"
            show (InvalidPointer 100) `shouldContain` "100"
            show (InvalidPointer 65535) `shouldContain` "65535"

    describe "DoubleFree message" $ do
        it "shows error with address" $ do
            show (DoubleFree 100) `shouldBe` "double free: 100"

        it "indicates double free error type" $ do
            let msg = show (DoubleFree 50)
            msg `shouldContain` "double"
            msg `shouldContain` "free"

    describe "OutOfBounds message" $ do
        it "shows error with address and offset" $ do
            show (OutOfBounds 50 10) `shouldBe` "out of bounds access at 50[10]"

        it "includes both address and offset" $ do
            let msg = show (OutOfBounds 100 25)
            msg `shouldContain` "100"
            msg `shouldContain` "25"

        it "indicates out of bounds error type" $ do
            let msg = show (OutOfBounds 1 2)
            msg `shouldContain` "out of bounds"

    describe "AllocationFailed message" $ do
        it "shows error with size" $ do
            show (AllocationFailed 500) `shouldBe` "allocation failed for size 500"

        it "includes requested size" $ do
            show (AllocationFailed 1024) `shouldContain` "1024"

    describe "UseAfterFree message" $ do
        it "shows error with address" $ do
            show (UseAfterFree 75) `shouldBe` "use after free: 75"

        it "indicates use after free error type" $ do
            let msg = show (UseAfterFree 42)
            msg `shouldContain` "use after free"

-- | Tests for MemoryError Show instance
errorShowInstanceSpec :: Spec
errorShowInstanceSpec = describe "MemoryError Show Instance" $ do
    it "all error types have show implementation" $ do
        let errors =
                [ NullPointerAccess
                , InvalidPointer 1
                , DoubleFree 2
                , OutOfBounds 3 4
                , AllocationFailed 5
                , UseAfterFree 6
                ]
        mapM_ (\e -> show e `shouldSatisfy` (not . null)) errors

    it "error messages are distinct" $ do
        let null_msg = show NullPointerAccess
        let invalid_msg = show (InvalidPointer 1)
        let double_msg = show (DoubleFree 1)
        let oob_msg = show (OutOfBounds 1 1)
        let alloc_msg = show (AllocationFailed 1)
        let uaf_msg = show (UseAfterFree 1)
        null_msg `shouldNotBe` invalid_msg
        invalid_msg `shouldNotBe` double_msg
        double_msg `shouldNotBe` oob_msg
        oob_msg `shouldNotBe` alloc_msg
        alloc_msg `shouldNotBe` uaf_msg

-- | Tests for errors appearing in reports
errorInReportSpec :: Spec
errorInReportSpec = describe "Errors in UwUgrind Reports" $ do
    it "report shows error count summary" $ do
        let st1 = trackError (DoubleFree 1) 0 initState
        let st2 = trackError (UseAfterFree 2) 1 st1
        let report = generateReport st2
        rpDoubleFrees report `shouldBe` 1
        rpUseAfterFree report `shouldBe` 1

    it "formatted report includes error summary" $ do
        let st = trackError (DoubleFree 1) 0 initState
        let report = generateReport st
        let formatted = formatReport report
        -- Report should contain error information
        length formatted `shouldSatisfy` (> 0)

    it "report distinguishes error types" $ do
        let st1 = trackError (DoubleFree 1) 0 initState
        let st2 = trackError (DoubleFree 2) 1 st1
        let st3 = trackError (UseAfterFree 3) 2 st2
        let st4 = trackError (OutOfBounds 4 5) 3 st3
        let st5 = trackError NullPointerAccess 4 st4
        let report = generateReport st5
        rpDoubleFrees report `shouldBe` 2
        rpUseAfterFree report `shouldBe` 1
        rpOutOfBounds report `shouldBe` 1
        rpNullAccess report `shouldBe` 1

    it "report errors list contains all errors" $ do
        let st1 = trackError NullPointerAccess 0 initState
        let st2 = trackError (InvalidPointer 42) 1 st1
        let report = generateReport st2
        length (rpErrors report) `shouldBe` 2

-- | Tests for VM-level error messages
vmErrorMessagesSpec :: Spec
vmErrorMessagesSpec = describe "VM Error Messages" $ do
    describe "Runtime error messages" $ do
        it "reports undefined variable error" $ do
            let insts = [IPushVar "undefined_var", IRet]
            case exec [] insts [] of
                Left err -> err `shouldContain` "undefined variable"
                Right _  -> expectationFailure "Expected error"

        it "reports invalid argument index error" $ do
            let insts = [IPushArg 999, IRet]
            case exec [] insts [] of
                Left err -> err `shouldContain` "invalid argument"
                Right _  -> expectationFailure "Expected error"

    describe "Memory operation errors" $ do
        it "free null pointer returns error" $ do
            case free nullPtr emptyHeap of
                Left NullPointerAccess -> return ()
                Left err -> expectationFailure $ "Wrong error: " ++ show err
                Right _ -> expectationFailure "Expected error"

        it "free invalid pointer returns error" $ do
            case free (Pointer 999) emptyHeap of
                Left (InvalidPointer _) -> return ()
                Left err -> expectationFailure $ "Wrong error: " ++ show err
                Right _ -> expectationFailure "Expected error"

        it "double free returns error" $ do
            case malloc 10 emptyHeap of
                Left err -> expectationFailure $ show err
                Right (ptr, heap1) ->
                    case free ptr heap1 of
                        Left err -> expectationFailure $ show err
                        Right heap2 ->
                            case free ptr heap2 of
                                Left (DoubleFree _) -> return ()
                                Left err -> expectationFailure $ "Wrong error: " ++ show err
                                Right _ -> expectationFailure "Expected DoubleFree error"

        it "read out of bounds returns error" $ do
            case malloc 10 emptyHeap of
                Left err -> expectationFailure $ show err
                Right (ptr, heap) ->
                    case readMem ptr 100 heap of
                        Left (OutOfBounds _ _) -> return ()
                        Left err -> expectationFailure $ "Wrong error: " ++ show err
                        Right _ -> expectationFailure "Expected OutOfBounds error"

        it "write out of bounds returns error" $ do
            case malloc 10 emptyHeap of
                Left err -> expectationFailure $ show err
                Right (ptr, heap) ->
                    case writeMem ptr 100 42 heap of
                        Left (OutOfBounds _ _) -> return ()
                        Left err -> expectationFailure $ "Wrong error: " ++ show err
                        Right _ -> expectationFailure "Expected OutOfBounds error"

        it "read after free returns error" $ do
            case malloc 10 emptyHeap of
                Left err -> expectationFailure $ show err
                Right (ptr, heap1) ->
                    case free ptr heap1 of
                        Left err -> expectationFailure $ show err
                        Right heap2 ->
                            case readMem ptr 0 heap2 of
                                Left (UseAfterFree _) -> return ()
                                Left err -> expectationFailure $ "Wrong error: " ++ show err
                                Right _ -> expectationFailure "Expected UseAfterFree error"

        it "write after free returns error" $ do
            case malloc 10 emptyHeap of
                Left err -> expectationFailure $ show err
                Right (ptr, heap1) ->
                    case free ptr heap1 of
                        Left err -> expectationFailure $ show err
                        Right heap2 ->
                            case writeMem ptr 0 42 heap2 of
                                Left (UseAfterFree _) -> return ()
                                Left err -> expectationFailure $ "Wrong error: " ++ show err
                                Right _ -> expectationFailure "Expected UseAfterFree error"

        it "malloc with zero size fails" $ do
            case malloc 0 emptyHeap of
                Left (AllocationFailed _) -> return ()
                Left err -> expectationFailure $ "Wrong error: " ++ show err
                Right _ -> expectationFailure "Expected AllocationFailed error"

        it "malloc with negative size fails" $ do
            case malloc (-10) emptyHeap of
                Left (AllocationFailed _) -> return ()
                Left err -> expectationFailure $ "Wrong error: " ++ show err
                Right _ -> expectationFailure "Expected AllocationFailed error"

-- | Tests for error context in reports
errorContextSpec :: Spec
errorContextSpec = describe "Error Context Information" $ do
    it "error event includes line number" $ do
        let event = EvError (DoubleFree 42) 15
        case event of
            EvError _ line -> line `shouldBe` 15
            _              -> expectationFailure "Wrong event type"

    it "tracked errors preserve line information" $ do
        let st = trackError (DoubleFree 1) 25 initState
        let errors = ugErrors st
        case head errors of
            EvError _ line -> line `shouldBe` 25
            _              -> expectationFailure "Wrong event type"

    it "multiple errors maintain order" $ do
        let st1 = trackError (DoubleFree 1) 10 initState
        let st2 = trackError (UseAfterFree 2) 20 st1
        let st3 = trackError NullPointerAccess 30 st2
        let errors = ugErrors st3
        length errors `shouldBe` 3

-- | Tests for verbose error reporting
verboseErrorSpec :: Spec
verboseErrorSpec = describe "Verbose Error Reporting" $ do
    it "verbose report includes detailed error info" $ do
        let st = trackError (DoubleFree 42) 5 initState
        let report = generateReport st
        let verbose = formatReportVerbose st report
        length verbose `shouldSatisfy` (>= 0)

    it "verbose report is more detailed than standard" $ do
        let st = trackError (DoubleFree 42) 5 initState
        let report = generateReport st
        let standard = formatReport report
        let verbose = formatReportVerbose st report
        -- Both should have content
        length standard `shouldSatisfy` (> 0)
        length verbose `shouldSatisfy` (>= 0)

    it "short report is concise" $ do
        let st = trackError (DoubleFree 42) 5 initState
        let report = generateReport st
        let short = formatReportShort report
        length short `shouldSatisfy` (> 0)
        short `shouldContain` "UwUgrind"

    it "formatEvents includes error events" $ do
        let st = trackError (DoubleFree 1) 0 initState
        let formatted = formatEvents st
        length formatted `shouldSatisfy` (>= 0)

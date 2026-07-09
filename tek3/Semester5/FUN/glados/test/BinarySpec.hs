{-
-- EPITECH PROJECT, 2025
-- GLaDOS
-- File description:
-- BinarySpec - Tests for binary serialization/deserialization
-- See TEST_DOCUMENTATION.md for detailed test purpose
-}

module BinarySpec (spec) where

import           Binary.Binary
import           Binary.Types         (formatVersionResult)
import qualified Binary.Types         as BT
import           Data.Binary.Put      (Put, putByteString, putWord32be,
                                       putWord8, runPut)
import qualified Data.ByteString      as BS
import qualified Data.ByteString.Lazy as LBS
import qualified Data.Map.Strict      as Map
import           Data.Word            (Word32)
import           System.Directory     (getTemporaryDirectory, removeFile)
import           System.IO            (hClose, openBinaryTempFile)
import           Test.Hspec
import           Util.List            (mkRuntimeList)
import           Util.String          (mkRuntimeString)
import           Version              (ReleaseInfo (..), getFormatVersion)
import           VM.Type

spec :: Spec
spec = do
    describe "Binary Serialization" $ do
        testMagicNumber
        testSerializeValue
        testSerializeInstruction
        testSerializeProgram
        testRoundTrip
        testBinaryImport
        testFormatVersion
        testTypeInstances

testMagicNumber :: Spec
testMagicNumber = describe "Magic number" $ do
    it "should be 'GLAD'" $ do
        magicNumber `shouldBe` LBS.toStrict (LBS.pack [0x47, 0x4C, 0x41, 0x44])

    it "should have default format version 1" $ do
        defaultFormatVersion `shouldBe` 1

testSerializeValue :: Spec
testSerializeValue = describe "Value serialization" $ do
    it "should serialize and deserialize VInt" $ do
        let val = VInt 42
        roundTripValue val `shouldBe` Right val

    it "should serialize and deserialize negative VInt" $ do
        let val = VInt (-100)
        roundTripValue val `shouldBe` Right val

    it "should serialize and deserialize VBool True" $ do
        let val = VBool True
        roundTripValue val `shouldBe` Right val

    it "should serialize and deserialize VBool False" $ do
        let val = VBool False
        roundTripValue val `shouldBe` Right val

    it "should serialize and deserialize VFloat" $ do
        let val = VFloat 3.14159
        roundTripValue val `shouldBe` Right val

    it "should serialize and deserialize VChar" $ do
        let val = VChar 'X'
        roundTripValue val `shouldBe` Right val

    it "should serialize and deserialize VString" $ do
        let val = VString (mkRuntimeString "Hello, GLaDOS!")
        roundTripValue val `shouldBe` Right val

    it "should serialize and deserialize empty VString" $ do
        let val = VString (mkRuntimeString "")
        roundTripValue val `shouldBe` Right val

    it "should serialize and deserialize VList" $ do
        let val = VList (mkRuntimeList [VInt 1, VInt 2, VInt 3])
        roundTripValue val `shouldBe` Right val

    it "should serialize and deserialize empty VList" $ do
        let val = VList (mkRuntimeList [])
        roundTripValue val `shouldBe` Right val

    it "should serialize and deserialize nested VList" $ do
        let val =
                VList
                    ( mkRuntimeList
                        [ VList (mkRuntimeList [VInt 1])
                        , VList (mkRuntimeList [VInt 2, VInt 3])
                        ]
                    )
        roundTripValue val `shouldBe` Right val

    it "should serialize and deserialize VNothing" $ do
        let val = VNothing
        roundTripValue val `shouldBe` Right val

    it "should serialize and deserialize VOp" $ do
        let val = VOp OAdd
        roundTripValue val `shouldBe` Right val

    it "should serialize and deserialize VPointer" $ do
        let val = VPointer (Pointer 12345)
        roundTripValue val `shouldBe` Right val

    it "should serialize and deserialize all operators" $ do
        mapM_
            (\op -> roundTripValue (VOp op) `shouldBe` Right (VOp op))
            [ OAdd
            , OSub
            , OMul
            , ODiv
            , OMod
            , OEq
            , ONotEq
            , OLess
            , OLessEq
            , OGreater
            , OGreaterEq
            , OAnd
            , OOr
            , ONot
            ]

testSerializeInstruction :: Spec
testSerializeInstruction = describe "Instruction serialization" $ do
    it "should serialize and deserialize IPush" $ do
        let insts = [IPush (VInt 42)]
        roundTripInstructions insts `shouldBe` Right insts

    it "should serialize and deserialize IPushArg" $ do
        let insts = [IPushArg 0, IPushArg 1, IPushArg 99]
        roundTripInstructions insts `shouldBe` Right insts

    it "should serialize and deserialize IPushVar" $ do
        let insts = [IPushVar "foo", IPushVar "bar"]
        roundTripInstructions insts `shouldBe` Right insts

    it "should serialize and deserialize ISetVar" $ do
        let insts = [ISetVar "result"]
        roundTripInstructions insts `shouldBe` Right insts

    it "should serialize and deserialize ICall" $ do
        let insts = [ICall]
        roundTripInstructions insts `shouldBe` Right insts

    it "should serialize and deserialize ICallFunc" $ do
        let insts = [ICallFunc "myFunction"]
        roundTripInstructions insts `shouldBe` Right insts

    it "should serialize and deserialize IRet" $ do
        let insts = [IRet]
        roundTripInstructions insts `shouldBe` Right insts

    it "should serialize and deserialize IJump (positive)" $ do
        let insts = [IJump 5]
        roundTripInstructions insts `shouldBe` Right insts

    it "should serialize and deserialize IJump (negative)" $ do
        let insts = [IJump (-10)]
        roundTripInstructions insts `shouldBe` Right insts

    it "should serialize and deserialize IJumpIfFalse (positive)" $ do
        let insts = [IJumpIfFalse 3]
        roundTripInstructions insts `shouldBe` Right insts

    it "should serialize and deserialize IJumpIfFalse (negative)" $ do
        let insts = [IJumpIfFalse (-5)]
        roundTripInstructions insts `shouldBe` Right insts

    it "should serialize and deserialize stack/utility instructions" $ do
        let insts =
                [ IPrint
                , IIndex
                , IGetLen
                , IToString
                , IMalloc
                , IFree
                , IMemRead
                , IMemWrite
                , IMemSize
                ]
        roundTripInstructions insts `shouldBe` Right insts

    it "should serialize and deserialize IBuildList" $ do
        let insts = [IBuildList 4]
        roundTripInstructions insts `shouldBe` Right insts

    it "should serialize and deserialize IIndex and IGetLen" $ do
        let insts = [IIndex, IGetLen]
        roundTripInstructions insts `shouldBe` Right insts

    it "should serialize and deserialize IToString" $ do
        let insts = [IToString]
        roundTripInstructions insts `shouldBe` Right insts

testSerializeProgram :: Spec
testSerializeProgram = describe "Program serialization" $ do
    it "should serialize and deserialize empty program" $ do
        let prog = BytecodeProgram Map.empty [] []
        roundTripProgram prog `shouldBe` Right prog

    it "should serialize and deserialize program with instructions only" $ do
        let insts = [IPush (VInt 1), IPush (VInt 2), IPush (VOp OAdd), ICall]
        let prog = BytecodeProgram Map.empty insts []
        roundTripProgram prog `shouldBe` Right prog

    it "should serialize and deserialize program with functions" $ do
        let func = VFunc ["a", "b"] [IPushVar "a", IPushVar "b", IPush (VOp OAdd), ICall, IRet]
        let env = Map.singleton "add" func
        let prog = BytecodeProgram env [ICallFunc "add"] []
        roundTripProgram prog `shouldBe` Right prog

    it "should serialize and deserialize program with multiple functions" $ do
        let add = VFunc ["a", "b"] [IPushVar "a", IPushVar "b", IPush (VOp OAdd), ICall, IRet]
        let sub = VFunc ["a", "b"] [IPushVar "a", IPushVar "b", IPush (VOp OSub), ICall, IRet]
        let env = Map.fromList [("add", add), ("sub", sub)]
        let prog = BytecodeProgram env [IPush (VInt 5), IPush (VInt 3), ICallFunc "add"] []
        roundTripProgram prog `shouldBe` Right prog

testRoundTrip :: Spec
testRoundTrip = describe "Round trip" $ do
    it "should handle complex nested structures" $ do
        let func =
                VFunc
                    ["x"]
                    [ IPushVar "x"
                    , IPush (VInt 0)
                    , IPush (VOp OGreater)
                    , ICall
                    , IJumpIfFalse 4
                    , IPushVar "x"
                    , IPush (VInt 1)
                    , IPush (VOp OSub)
                    , ICall
                    , IJump (-8)
                    , IPushVar "x"
                    , IRet
                    ]
        let env = Map.singleton "countdown" func
        let main = [IPush (VInt 10), ICallFunc "countdown"]
        let prog = BytecodeProgram env main []
        roundTripProgram prog `shouldBe` Right prog

    it "should reject invalid magic number" $ do
        let badData = LBS.pack [0x00, 0x00, 0x00, 0x00]
        deserializeProgram badData `shouldSatisfy` isLeft

    it "should reject unsupported version" $ do
        let badData = LBS.pack [0x47, 0x4C, 0x41, 0x44, 0xFF]
        deserializeProgram badData `shouldSatisfy` isLeft

    describe "BinaryError - Eq instance" $ do
        it "InvalidMagicNumber equals itself" $ do
            InvalidMagicNumber `shouldBe` InvalidMagicNumber

        it "InvalidMagicNumber not equals UnsupportedVersion" $ do
            (InvalidMagicNumber /= UnsupportedVersion 2) `shouldBe` True

        it "UnsupportedVersion 1 equals UnsupportedVersion 1" $ do
            UnsupportedVersion 1 `shouldBe` UnsupportedVersion 1

        it "UnsupportedVersion 1 not equals UnsupportedVersion 2" $ do
            (UnsupportedVersion 1 /= UnsupportedVersion 2) `shouldBe` True

        it "CorruptedData equals itself with same message" $ do
            CorruptedData "test" `shouldBe` CorruptedData "test"

        it "CorruptedData not equals with different message" $ do
            (CorruptedData "error1" /= CorruptedData "error2") `shouldBe` True

        it "IOError equals itself with same message" $ do
            IOError "read failed" `shouldBe` IOError "read failed"

        it "IOError not equals with different message" $ do
            (IOError "error1" /= IOError "error2") `shouldBe` True

        it "different error types not equal" $ do
            (InvalidMagicNumber /= CorruptedData "test") `shouldBe` True
            (UnsupportedVersion 1 /= IOError "failed") `shouldBe` True

    describe "BinaryError - Show instance" $ do
        it "shows InvalidMagicNumber" $ do
            show InvalidMagicNumber `shouldSatisfy` \s -> length s > 0

        it "shows UnsupportedVersion" $ do
            show (UnsupportedVersion 5) `shouldContain` "5"

        it "shows CorruptedData" $ do
            show (CorruptedData "invalid") `shouldContain` "invalid"

        it "shows IOError" $ do
            show (IOError "permission denied") `shouldContain` "permission denied"

    describe "BinaryImport - Eq instance" $ do
        it "BISpecific equals itself with same data" $ do
            BISpecific ["foo", "bar"] "test.owo" `shouldBe` BISpecific ["foo", "bar"] "test.owo"

        it "BISpecific not equals with different functions" $ do
            (BISpecific ["foo"] "test.owo" /= BISpecific ["bar"] "test.owo") `shouldBe` True

        it "BISpecific not equals with different path" $ do
            (BISpecific ["foo"] "a.owo" /= BISpecific ["foo"] "b.owo") `shouldBe` True

        it "BIAll equals itself with same path" $ do
            BIAll "lib.owo" `shouldBe` BIAll "lib.owo"

        it "BIAll not equals with different path" $ do
            (BIAll "a.owo" /= BIAll "b.owo") `shouldBe` True

        it "BISpecific not equals BIAll even with same path" $ do
            (BISpecific ["foo"] "lib.owo" /= BIAll "lib.owo") `shouldBe` True

        it "BISpecific with empty functions equals itself" $ do
            BISpecific [] "empty.owo" `shouldBe` BISpecific [] "empty.owo"

    describe "BinaryImport - Show instance" $ do
        it "shows BISpecific" $ do
            show (BISpecific ["foo"] "lib.owo") `shouldSatisfy` \s -> length s > 0

        it "shows BISpecific with multiple functions" $ do
            show (BISpecific ["a", "b", "c"] "lib.owo") `shouldSatisfy` \s -> length s > 0

        it "shows BIAll" $ do
            show (BIAll "utils.owo") `shouldSatisfy` \s -> length s > 0

    describe "BytecodeProgram - Eq instance" $ do
        it "BytecodeProgram equals itself with same content" $ do
            let prog1 = BytecodeProgram Map.empty [] []
            let prog2 = BytecodeProgram Map.empty [] []
            prog1 `shouldBe` prog2

        it "BytecodeProgram with functions equals itself" $ do
            let func = VFunc ["x"] [IPushArg 0, IRet]
            let prog1 = BytecodeProgram (Map.singleton "f" func) [] []
            let prog2 = BytecodeProgram (Map.singleton "f" func) [] []
            prog1 `shouldBe` prog2

        it "BytecodeProgram with different functions not equal" $ do
            let func1 = VFunc ["x"] [IPushArg 0, IRet]
            let func2 = VFunc ["y"] [IPushArg 0, IRet]
            let prog1 = BytecodeProgram (Map.singleton "f" func1) [] []
            let prog2 = BytecodeProgram (Map.singleton "f" func2) [] []
            (prog1 /= prog2) `shouldBe` True

        it "BytecodeProgram with instructions equals itself" $ do
            let prog1 = BytecodeProgram Map.empty [IPush (VInt 5)] []
            let prog2 = BytecodeProgram Map.empty [IPush (VInt 5)] []
            prog1 `shouldBe` prog2

        it "BytecodeProgram with different instructions not equal" $ do
            let prog1 = BytecodeProgram Map.empty [IPush (VInt 5)] []
            let prog2 = BytecodeProgram Map.empty [IPush (VInt 6)] []
            (prog1 /= prog2) `shouldBe` True

        it "BytecodeProgram with imports equals itself" $ do
            let prog1 = BytecodeProgram Map.empty [] [BIAll "lib.owo"]
            let prog2 = BytecodeProgram Map.empty [] [BIAll "lib.owo"]
            prog1 `shouldBe` prog2

        it "BytecodeProgram with different imports not equal" $ do
            let prog1 = BytecodeProgram Map.empty [] [BIAll "a.owo"]
            let prog2 = BytecodeProgram Map.empty [] [BIAll "b.owo"]
            (prog1 /= prog2) `shouldBe` True

    describe "BytecodeProgram - Show instance" $ do
        it "shows BytecodeProgram" $ do
            let prog = BytecodeProgram Map.empty [] []
            show prog `shouldSatisfy` \s -> length s > 0

        it "shows BytecodeProgram with functions" $ do
            let func = VFunc ["x"] [IPushArg 0, IRet]
            let prog = BytecodeProgram (Map.singleton "f" func) [] []
            show prog `shouldSatisfy` \s -> length s > 0

        it "shows BytecodeProgram with instructions" $ do
            let prog = BytecodeProgram Map.empty [IPush (VInt 42)] []
            show prog `shouldSatisfy` \s -> length s > 0

        it "shows BytecodeProgram with imports" $ do
            let prog = BytecodeProgram Map.empty [] [BIAll "lib.owo"]
            show prog `shouldSatisfy` \s -> length s > 0

testBinaryImport :: Spec
testBinaryImport = describe "BinaryImport serialization" $ do
    it "should serialize and deserialize BISpecific import" $ do
        let imports = [BISpecific ["add", "sub"] "math.owo"]
        let prog = BytecodeProgram Map.empty [] imports
        case roundTripProgram prog of
            Left err     -> expectationFailure $ show err
            Right result -> bcImports result `shouldBe` imports

    it "should serialize and deserialize BIAll import" $ do
        let imports = [BIAll "utils.owo"]
        let prog = BytecodeProgram Map.empty [] imports
        case roundTripProgram prog of
            Left err     -> expectationFailure $ show err
            Right result -> bcImports result `shouldBe` imports

    it "should serialize and deserialize multiple imports" $ do
        let imports = [BISpecific ["foo"] "a.owo", BIAll "b.owo", BISpecific ["bar", "baz"] "c.owo"]
        let prog = BytecodeProgram Map.empty [] imports
        case roundTripProgram prog of
            Left err     -> expectationFailure $ show err
            Right result -> bcImports result `shouldBe` imports

    it "should serialize program with functions, instructions and imports" $ do
        let func = VFunc ["x"] [IPushArg 0, IRet]
        let env = Map.singleton "id" func
        let insts = [IPush (VInt 5), ICallFunc "id"]
        let imports = [BISpecific ["helper"] "lib.owo"]
        let prog = BytecodeProgram env insts imports
        case roundTripProgram prog of
            Left err -> expectationFailure $ show err
            Right result -> do
                bcFunctions result `shouldBe` env
                bcInstructions result `shouldBe` insts
                bcImports result `shouldBe` imports

    describe "Binary deserialization error handling" $ do
        it "fails on unknown operator code" $ do
            let bs = corruptInstruction $ do
                    putWord8 BT.opPush
                    putWord8 BT.tagOp
                    putWord8 0xFF
            expectCorrupted bs "Unknown operator code"

        it "fails on unknown value tag" $ do
            let bs = corruptInstruction $ do
                    putWord8 BT.opPush
                    putWord8 0xFF
            expectCorrupted bs "Unknown value tag"

        it "fails on unknown opcode" $ do
            let bs = corruptInstruction $ putWord8 0xFF
            expectCorrupted bs "Unknown opcode"

        it "fails on unknown import tag" $ do
            let bs =
                    buildProgram
                        0
                        (return ())
                        1
                        (putWord8 0xFF)
            expectCorruptedProgram bs "Unknown import tag"

        it "fails on invalid magic number" $ do
            let bs =
                    runPut $ do
                        putByteString (BS.pack [0, 0, 0, 0])
                        putWord8 defaultFormatVersion
                        putWord32be 0
                        putWord32be 0
                        putWord32be 0
            expectCorruptedProgram bs "bad magic number"

    describe "readBytecode" $ do
        it "loads a program written to disk" $ do
            tmpDir <- getTemporaryDirectory
            (path, handle) <- openBinaryTempFile tmpDir "binary-spec.bc"
            hClose handle
            let env = Map.singleton "const" (VInt 1)
                insts = [IPush (VInt 99)]
                imports = [BIAll "stdlib.owo"]
            writeBytecode path env insts imports
            readBytecode path `shouldReturn` Right (BytecodeProgram env insts imports)
            removeFile path

roundTripValue :: Value -> Either BinaryError Value
roundTripValue val = do
    let insts = [IPush val]
    result <- deserialize (serializeWith defaultFormatVersion insts)
    case result of
        [IPush v] -> Right v
        _ -> Left (CorruptedData "Unexpected instruction after round-trip")

roundTripInstructions :: [Instruction] -> Either BinaryError [Instruction]
roundTripInstructions = deserialize . serializeWith defaultFormatVersion

roundTripProgram :: BytecodeProgram -> Either BinaryError BytecodeProgram
roundTripProgram prog =
    deserializeProgram (serializeProgramWith defaultFormatVersion (bcFunctions prog) (bcInstructions prog) (bcImports prog))

isLeft :: Either a b -> Bool
isLeft (Left _) = True
isLeft _        = False

buildProgram :: Word32 -> Put -> Word32 -> Put -> LBS.ByteString
buildProgram instCount instBody importCount importBody =
    runPut $ do
        putByteString magicNumber
        putWord8 defaultFormatVersion
        putWord32be 0
        putWord32be instCount
        instBody
        putWord32be importCount
        importBody

corruptInstruction :: Put -> LBS.ByteString
corruptInstruction instPut = buildProgram 1 instPut 0 (return ())

expectCorrupted :: LBS.ByteString -> String -> Expectation
expectCorrupted bs expected =
    case deserialize bs of
        Left (CorruptedData msg) ->
            msg `shouldContain` expected
        Left err -> expectationFailure $ "Unexpected error: " ++ show err
        Right _ -> expectationFailure "Expected deserialization to fail"

expectCorruptedProgram :: LBS.ByteString -> String -> Expectation
expectCorruptedProgram bs expected =
    case deserializeProgram bs of
        Left (CorruptedData msg) ->
            msg `shouldContain` expected
        Left err -> expectationFailure $ "Unexpected error: " ++ show err
        Right _ -> expectationFailure "Expected program deserialization to fail"

testFormatVersion :: Spec
testFormatVersion = describe "Format version" $ do
    it "getFormatVersionIO returns a Word8" $ do
        version' <- getFormatVersionIO
        version' `shouldSatisfy` (\v -> v > 0)

    it "defaultFormatVersion is 1" $ do
        defaultFormatVersion `shouldBe` 1

    it "formatVersionResult uses provided release info" $ do
        let release = ReleaseInfo "1.2.3" "name" "desc"
        formatVersionResult (Right release) `shouldBe` getFormatVersion release

    it "formatVersionResult falls back to default on error" $ do
        formatVersionResult (Left "error") `shouldBe` defaultFormatVersion

testTypeInstances :: Spec
testTypeInstances = describe "Binary types - Eq and Show" $ do
    it "BinaryError equality and show" $ do
        let err1 = BT.InvalidMagicNumber
            err2 = BT.InvalidMagicNumber
        err1 `shouldBe` err2
        show err1 `shouldContain` "InvalidMagicNumber"

    it "BinaryImport equality and show" $ do
        let imp1 = BT.BISpecific ["foo"] "foo.owo"
            imp2 = BT.BISpecific ["foo"] "foo.owo"
            imp3 = BT.BIAll "bar.owo"
        imp1 `shouldBe` imp2
        imp1 /= imp3 `shouldBe` True
        show imp3 `shouldContain` "BIAll"

    it "BytecodeProgram equality compares all fields" $ do
        let f = Map.singleton "main" (VInt 1)
            insts = [IPush (VInt 1)]
            imports = [BT.BIAll "lib.owo"]
            prog1 = BT.BytecodeProgram f insts imports
            prog2 = BT.BytecodeProgram f insts imports
            prog3 = BT.BytecodeProgram Map.empty [] []
        prog1 `shouldBe` prog2
        prog1 /= prog3 `shouldBe` True
        show prog1 `shouldContain` "BytecodeProgram"

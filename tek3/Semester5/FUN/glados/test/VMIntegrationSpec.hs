{-
-- EPITECH PROJECT, 2025
-- GLaDOS
-- File description:
-- VMIntegrationSpec - Tests for VM.Integration module
-- See TEST_DOCUMENTATION.md for detailed test purpose
-}

module VMIntegrationSpec (spec) where

import           Test.Hspec
import           Util.String    (mkRuntimeString)
import           VM.Integration (runProgram, runProgramWithArgs)
import           VM.Type        (Value (..))

spec :: Spec
spec = describe "VM.Integration - runProgram" $ do
    describe "Basic Programs" $ do
        it "runs a simple program with one statement" $ do
            let source = "~ show 42"
            case runProgram "test.uwu" source of
                Right (outputs, val) -> do
                    outputs `shouldBe` [VInt 42]
                    val `shouldBe` VNothing
                Left err -> expectationFailure $ "Expected success, got: " ++ show err

        it "runs a program with multiple statements" $ do
            let source = "~ show 1\n~ show 2\n~ show 3"
            case runProgram "test.uwu" source of
                Right (outputs, val) -> do
                    outputs `shouldBe` [VInt 1, VInt 2, VInt 3]
                    val `shouldBe` VNothing
                Left err -> expectationFailure $ "Expected success, got: " ++ show err

        it "runs a program with variable assignment" $ do
            let source = "~ int x = 42\n~ show x"
            case runProgram "test.uwu" source of
                Right (outputs, val) -> do
                    outputs `shouldBe` [VInt 42]
                    val `shouldBe` VNothing
                Left err -> expectationFailure $ "Expected success, got: " ++ show err

        it "runs a program with arithmetic" $ do
            let source = "~ int x = 5 + 3\n~ show x"
            case runProgram "test.uwu" source of
                Right (outputs, val) -> do
                    outputs `shouldBe` [VInt 8]
                    val `shouldBe` VNothing
                Left err -> expectationFailure $ "Expected success, got: " ++ show err

    describe "Programs with Functions" $ do
        it "runs a program with a simple function" $ do
            let source = "fun add int a, int b -> int\n~ push a + b\nnofun\n~ show add(5, 3)"
            case runProgram "test.uwu" source of
                Right (outputs, val) -> do
                    outputs `shouldBe` [VInt 8]
                    val `shouldBe` VNothing
                Left err -> expectationFailure $ "Expected success, got: " ++ show err

        it "runs a program with multiple functions" $ do
            let source = "fun double int x -> int\n~ push x * 2\nnofun\nfun triple int x -> int\n~ push x * 3\nnofun\n~ show double(5)\n~ show triple(5)"
            case runProgram "test.uwu" source of
                Right (outputs, val) -> do
                    outputs `shouldBe` [VInt 10, VInt 15]
                    val `shouldBe` VNothing
                Left err -> expectationFailure $ "Expected success, got: " ++ show err

        it "runs a program with function returning nothing" $ do
            let source = "fun print int x -> nothing\n~ show x\nnofun\n~ print(42)"
            case runProgram "test.uwu" source of
                Right (outputs, val) -> do
                    outputs `shouldBe` [VInt 42]
                    val `shouldBe` VNothing
                Left err -> expectationFailure $ "Expected success, got: " ++ show err

    describe "Programs with Control Flow" $ do
        it "runs a program with if statement" $ do
            let source = "~ if 5 > 3\n~ show 1\n~ else\n~ show 2\n~ noif"
            case runProgram "test.uwu" source of
                Right (outputs, val) -> do
                    outputs `shouldBe` [VInt 1]
                    val `shouldBe` VNothing
                Left err -> expectationFailure $ "Expected success, got: " ++ show err

        it "runs a program with loop-for" $ do
            let source = "~ loop i from 0 to 3\n~ show i\n~ noloop"
            case runProgram "test.uwu" source of
                Right (outputs, val) -> do
                    outputs `shouldBe` [VInt 0, VInt 1, VInt 2, VInt 3]
                    val `shouldBe` VNothing
                Left err -> expectationFailure $ "Expected success, got: " ++ show err

        it "runs a program with loop-while" $ do
            let source = "~ int x = 0\n~ loop if x < 3\n~ show x\n~ x += 1\n~ noloop"
            case runProgram "test.uwu" source of
                Right (outputs, val) -> do
                    outputs `shouldBe` [VInt 0, VInt 1, VInt 2]
                    val `shouldBe` VNothing
                Left err -> expectationFailure $ "Expected success, got: " ++ show err

    describe "Programs with Strings" $ do
        it "runs a program with string operations" $ do
            let source = "~ string s = \"hello\"\n~ show s"
            case runProgram "test.uwu" source of
                Right (outputs, val) -> do
                    outputs `shouldBe` [VString (mkRuntimeString "hello")]
                    val `shouldBe` VNothing
                Left err -> expectationFailure $ "Expected success, got: " ++ show err

        it "runs a program with string concatenation" $ do
            let source = "~ string s = \"hello\" + \" world\"\n~ show s"
            case runProgram "test.uwu" source of
                Right (outputs, val) -> do
                    outputs `shouldBe` [VString (mkRuntimeString "hello world")]
                    val `shouldBe` VNothing
                Left err -> expectationFailure $ "Expected success, got: " ++ show err

    describe "Programs with Lists" $ do
        it "runs a program with list operations" $ do
            let source = "~ list int lst = [1, 2, 3]\n~ show lst[0]"
            case runProgram "test.uwu" source of
                Right (outputs, val) -> do
                    outputs `shouldBe` [VInt 1]
                    val `shouldBe` VNothing
                Left err -> expectationFailure $ "Expected success, got: " ++ show err

    describe "Error Handling" $ do
        it "returns parse error for invalid syntax" $ do
            let source = "~ invalid syntax here"
            case runProgram "test.uwu" source of
                Left (Left _) -> return () -- Expected parse error
                Left (Right err) -> expectationFailure $ "Expected parse error, got runtime error: " ++ err
                Right _ -> expectationFailure "Expected error, got success"

        it "returns runtime error for division by zero" $ do
            let source = "~ int x = 10 / 0"
            case runProgram "test.uwu" source of
                Left (Right err) -> do
                    err `shouldContain` "division by zero"
                Left (Left _) -> expectationFailure "Expected runtime error, got parse error"
                Right _ -> expectationFailure "Expected error, got success"

        it "returns runtime error for undefined variable" $ do
            let source = "~ show undefined_var"
            case runProgram "test.uwu" source of
                Left (Right err) -> do
                    err `shouldContain` "undefined"
                Left (Left _) -> expectationFailure "Expected runtime error, got parse error"
                Right _ -> expectationFailure "Expected error, got success"

    describe "Empty Programs" $ do
        it "runs an empty program" $ do
            let source = ""
            case runProgram "test.uwu" source of
                Right (outputs, val) -> do
                    outputs `shouldBe` []
                    val `shouldBe` VNothing
                Left err -> expectationFailure $ "Expected success, got: " ++ show err

        it "runs a program with only whitespace" $ do
            let source = "   \n\n   "
            case runProgram "test.uwu" source of
                Right (outputs, val) -> do
                    outputs `shouldBe` []
                    val `shouldBe` VNothing
                Left err -> expectationFailure $ "Expected success, got: " ++ show err

    describe "runProgramWithArgs" $ do
        it "passes argc and argv to the program" $ do
            let source = "~ show argc\n~ show argv[0]"
            case runProgramWithArgs "args.uwu" source ["hello"] of
                Right (outputs, val) -> do
                    outputs `shouldBe` [VInt 1, VString (mkRuntimeString "hello")]
                    val `shouldBe` VNothing
                Left err -> expectationFailure $ "Expected success, got: " ++ show err

        it "handles parse errors when arguments are provided" $ do
            let source = "~ invalid syntax"
            case runProgramWithArgs "args.uwu" source [] of
                Left (Left _) -> return ()
                Left (Right err) -> expectationFailure $ "Expected parse error, got runtime error: " ++ err
                Right _ -> expectationFailure "Expected parse error, got success"

        it "returns runtime error for invalid operation when args are provided" $ do
            let source = "~ show undefined_var"
            case runProgramWithArgs "args.uwu" source ["unused"] of
                Left (Right err) -> err `shouldContain` "undefined"
                Left (Left _) -> expectationFailure "Expected runtime error, got parse error"
                Right _ -> expectationFailure "Expected runtime error, got success"

        it "runs functions with provided arguments" $ do
            let source =
                    "fun echo string s -> string\n"
                        ++ "~ push s\n"
                        ++ "nofun\n"
                        ++ "~ show echo(argv[0])"
            case runProgramWithArgs "args_fun.uwu" source ["ping"] of
                Right (outputs, val) -> do
                    outputs `shouldBe` [VString (mkRuntimeString "ping")]
                    val `shouldBe` VNothing
                Left err -> expectationFailure $ "Expected success, got: " ++ show err

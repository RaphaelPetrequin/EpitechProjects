{-
-- EPITECH PROJECT, 2025
-- GLaDOS
-- File description:
-- LinkerSpec - Tests for multi-file linking
-- See TEST_DOCUMENTATION.md for detailed test purpose
-}

module LinkerSpec (spec) where

import qualified Data.Map.Strict as Map
import           Test.Hspec

import           Binary.Types    (BinaryImport (..))
import           Linker.Linker   (LinkError (..), linkBytecodePrograms,
                                  linkPrograms, linkWithImports,
                                  mergeEnvironments, validateMainEntry)
import           VM.Exec         (execWithEnv)
import           VM.Type         (Instruction (..), Operator (..), Value (..))

spec :: Spec
spec = do
    describe "Linker - mergeEnvironments" $ do
        it "merges empty list returns empty environment" $ do
            mergeEnvironments [] `shouldBe` Right Map.empty

        it "merges single unit" $ do
            let env = Map.fromList [("foo", VFunc [] [IPush (VInt 1), IRet])]
            let unit = ("file1.uwu", env, [])
            mergeEnvironments [unit] `shouldBe` Right env

        it "merges multiple units with different functions" $ do
            let env1 = Map.fromList [("foo", VFunc [] [IPush (VInt 1), IRet])]
            let env2 = Map.fromList [("bar", VFunc [] [IPush (VInt 2), IRet])]
            let unit1 = ("file1.uwu", env1, [])
            let unit2 = ("file2.uwu", env2, [])
            let expected =
                    Map.fromList
                        [ ("foo", VFunc [] [IPush (VInt 1), IRet])
                        , ("bar", VFunc [] [IPush (VInt 2), IRet])
                        ]
            mergeEnvironments [unit1, unit2] `shouldBe` Right expected

        it "detects duplicate function" $ do
            let env1 = Map.fromList [("foo", VFunc [] [IPush (VInt 1), IRet])]
            let env2 = Map.fromList [("foo", VFunc [] [IPush (VInt 2), IRet])]
            let unit1 = ("file1.uwu", env1, [])
            let unit2 = ("file2.uwu", env2, [])
            mergeEnvironments [unit1, unit2]
                `shouldBe` Left (DuplicateFunction "foo" "<previous>" "file2.uwu")

        it "propagates merge errors when duplicates appear before later units" $ do
            let mkFunc n = VFunc [] [IPush (VInt n), IRet]
            let envBase = Map.singleton "foo" (mkFunc 1)
            let envDup = Map.fromList [("foo", mkFunc 2), ("bar", mkFunc 3)]
            let envTail = Map.singleton ("baz") (mkFunc 4)
            let units =
                    [ ("base.uwu", envBase, [])
                    , ("dup.uwu", envDup, [])
                    , ("tail.uwu", envTail, [])
                    ]
            mergeEnvironments units
                `shouldBe` Left (DuplicateFunction "foo" "<previous>" "dup.uwu")

    describe "Linker - validateMainEntry" $ do
        it "returns error when no main function" $ do
            let env = Map.fromList [("foo", VFunc [] [IRet])]
            validateMainEntry env `shouldBe` Left NoMainFunction

        it "succeeds when main function exists" $ do
            let mainFunc = VFunc [] [IPush (VInt 42), IRet]
            let env = Map.fromList [("main", mainFunc)]
            validateMainEntry env `shouldBe` Right mainFunc

    describe "Linker - linkPrograms" $ do
        it "returns error on empty program" $ do
            linkPrograms [] `shouldBe` Left EmptyProgram

        it "returns error when no main function" $ do
            let env = Map.fromList [("foo", VFunc [] [IRet])]
            let unit = ("file.uwu", env, [])
            linkPrograms [unit] `shouldBe` Left NoMainFunction

        it "links single file with main" $ do
            let mainFunc = VFunc [] [IPush (VInt 42), IRet]
            let env = Map.fromList [("main", mainFunc)]
            let unit = ("main.uwu", env, [])
            case linkPrograms [unit] of
                Left err -> expectationFailure $ show err
                Right (linkedEnv, insts) -> do
                    Map.lookup "main" linkedEnv `shouldBe` Just mainFunc
                    insts `shouldBe` [ICallFunc "main"]

        it "links multiple files" $ do
            let addFunc =
                    VFunc
                        ["a", "b"]
                        [IPushArg 0, IPushArg 1, IPush (VOp OAdd), ICall, IRet]
            let mainFunc =
                    VFunc
                        []
                        [IPush (VInt 3), IPush (VInt 5), ICallFunc "add", IRet]
            let env1 = Map.fromList [("add", addFunc)]
            let env2 = Map.fromList [("main", mainFunc)]
            let unit1 = ("math.uwu", env1, [])
            let unit2 = ("main.uwu", env2, [])
            case linkPrograms [unit1, unit2] of
                Left err -> expectationFailure $ show err
                Right (linkedEnv, _) -> do
                    Map.member "add" linkedEnv `shouldBe` True
                    Map.member "main" linkedEnv `shouldBe` True

    describe "Linker - Execution Integration" $ do
        it "executes linked program with function call across files" $ do
            let addFunc =
                    VFunc
                        ["a", "b"]
                        [IPushArg 0, IPushArg 1, IPush (VOp OAdd), ICall, IRet]
            let mainFunc =
                    VFunc
                        []
                        [IPush (VInt 3), IPush (VInt 5), ICallFunc "add", IRet]
            let env1 = Map.fromList [("add", addFunc)]
            let env2 = Map.fromList [("main", mainFunc)]
            let unit1 = ("math.uwu", env1, [])
            let unit2 = ("main.uwu", env2, [])
            case linkPrograms [unit1, unit2] of
                Left err -> expectationFailure $ show err
                Right (linkedEnv, insts) -> do
                    case execWithEnv linkedEnv [] insts [] of
                        Left err          -> expectationFailure err
                        Right (val, _, _) -> val `shouldBe` VInt 8

        it "executes linked program with nested function calls" $ do
            let doubleFunc =
                    VFunc
                        ["x"]
                        [IPushArg 0, IPush (VInt 2), IPush (VOp OMul), ICall, IRet]
            let quadFunc =
                    VFunc
                        ["x"]
                        [IPushArg 0, ICallFunc "double", ICallFunc "double", IRet]
            let mainFunc =
                    VFunc
                        []
                        [IPush (VInt 3), ICallFunc "quad", IRet]
            let env1 = Map.fromList [("double", doubleFunc)]
            let env2 = Map.fromList [("quad", quadFunc)]
            let env3 = Map.fromList [("main", mainFunc)]
            let unit1 = ("double.uwu", env1, [])
            let unit2 = ("quad.uwu", env2, [])
            let unit3 = ("main.uwu", env3, [])
            case linkPrograms [unit1, unit2, unit3] of
                Left err -> expectationFailure $ show err
                Right (linkedEnv, insts) -> do
                    case execWithEnv linkedEnv [] insts [] of
                        Left err          -> expectationFailure err
                        Right (val, _, _) -> val `shouldBe` VInt 12

        it "handles functions with multiple parameters" $ do
            let mulFunc =
                    VFunc
                        ["a", "b"]
                        [IPushArg 0, IPushArg 1, IPush (VOp OMul), ICall, IRet]
            let mainFunc =
                    VFunc
                        []
                        [IPush (VInt 7), IPush (VInt 6), ICallFunc "mul", IRet]
            let env1 = Map.fromList [("mul", mulFunc)]
            let env2 = Map.fromList [("main", mainFunc)]
            case linkPrograms [("mul.uwu", env1, []), ("main.uwu", env2, [])] of
                Left err -> expectationFailure $ show err
                Right (linkedEnv, insts) -> do
                    case execWithEnv linkedEnv [] insts [] of
                        Left err          -> expectationFailure err
                        Right (val, _, _) -> val `shouldBe` VInt 42

    describe "Linker - Error Messages" $ do
        it "shows proper error for no main" $ do
            show NoMainFunction `shouldBe` "Link error: No 'main' function defined"

        it "shows proper error for duplicate function" $ do
            show (DuplicateFunction "foo" "a.uwu" "b.uwu")
                `shouldBe` "Link error: Function 'foo' defined in both a.uwu and b.uwu"

        it "shows proper error for empty program" $ do
            show EmptyProgram `shouldBe` "Link error: No source files provided"

        it "shows proper error for unresolved import" $ do
            show (UnresolvedImport "missing" "main.owo")
                `shouldBe` "Link error: Unresolved import 'missing' in main.owo"

    describe "Linker - linkWithImports" $ do
        it "returns error on empty program" $ do
            linkWithImports [] `shouldBe` Left EmptyProgram

        it "links files with no imports" $ do
            let mainFunc = VFunc [] [IPush (VInt 42), IRet]
            let env = Map.fromList [("main", mainFunc)]
            let unit = ("main.owo", env, [], [])
            case linkWithImports [unit] of
                Left err -> expectationFailure $ show err
                Right (linkedEnv, _) ->
                    Map.lookup "main" linkedEnv `shouldBe` Just mainFunc

        it "links files with BIAll import" $ do
            let addFunc =
                    VFunc
                        ["a", "b"]
                        [IPushArg 0, IPushArg 1, IPush (VOp OAdd), ICall, IRet]
            let mainFunc =
                    VFunc
                        []
                        [IPush (VInt 3), IPush (VInt 5), ICallFunc "add", IRet]
            let env1 = Map.fromList [("add", addFunc)]
            let env2 = Map.fromList [("main", mainFunc)]
            let unit1 = ("lib.owo", env1, [], [])
            let unit2 = ("main.owo", env2, [], [BIAll "lib.owo"])
            case linkWithImports [unit1, unit2] of
                Left err -> expectationFailure $ show err
                Right (linkedEnv, _) -> do
                    Map.member "add" linkedEnv `shouldBe` True
                    Map.member "main" linkedEnv `shouldBe` True

        it "links files with BISpecific import" $ do
            let addFunc =
                    VFunc
                        ["a", "b"]
                        [IPushArg 0, IPushArg 1, IPush (VOp OAdd), ICall, IRet]
            let subFunc =
                    VFunc
                        ["a", "b"]
                        [IPushArg 0, IPushArg 1, IPush (VOp OSub), ICall, IRet]
            let mainFunc =
                    VFunc
                        []
                        [IPush (VInt 3), IPush (VInt 5), ICallFunc "add", IRet]
            let env1 = Map.fromList [("add", addFunc), ("sub", subFunc)]
            let env2 = Map.fromList [("main", mainFunc)]
            let unit1 = ("lib.owo", env1, [], [])
            let unit2 = ("main.owo", env2, [], [BISpecific ["add"] "lib.owo"])
            case linkWithImports [unit1, unit2] of
                Left err -> expectationFailure $ show err
                Right (linkedEnv, _) -> do
                    Map.member "add" linkedEnv `shouldBe` True
                    Map.member "main" linkedEnv `shouldBe` True
                    Map.member "sub" linkedEnv `shouldBe` True

        it "returns error for unresolved import" $ do
            let mainFunc = VFunc [] [ICallFunc "missing", IRet]
            let env = Map.fromList [("main", mainFunc)]
            let unit = ("main.owo", env, [], [BISpecific ["missing"] "lib.owo"])
            linkWithImports [unit] `shouldBe` Left (UnresolvedImport "missing" "main.owo")

        it "stops resolving imports after the first unresolved entry" $ do
            let helper = VFunc [] [IPush (VInt 1), IRet]
            let envLib = Map.singleton "helper" helper
            let envMain =
                    Map.singleton
                        "main"
                        (VFunc [] [ICallFunc "helper", IRet])
            let units =
                    [ ("lib.owo", envLib, [], [])
                    ,
                        ( "main.owo"
                        , envMain
                        , []
                        , [BISpecific ["missing"] "lib.owo", BIAll "lib.owo"]
                        )
                    ]
            linkWithImports units
                `shouldBe` Left (UnresolvedImport "missing" "main.owo")

        it "resolves BISpecific using base file names" $ do
            let helperFunc = VFunc [] [IPush (VInt 1), IRet]
            let envHelper = Map.singleton "helper" helperFunc
            let envMain = Map.singleton "main" (VFunc [] [ICallFunc "helper", IRet])
            let units =
                    [ ("modules/helper.owo", envHelper, [], [])
                    , ("apps/main.owo", envMain, [], [BISpecific ["helper"] "modules/helper.owo"])
                    ]
            case linkWithImports units of
                Left err -> expectationFailure $ show err
                Right (linkedEnv, _) ->
                    Map.lookup "helper" linkedEnv `shouldBe` Just helperFunc

        it "skips duplicate imports without failing" $ do
            let shared = VFunc [] [IRet]
            let envLib = Map.singleton "shared" shared
            let envMain = Map.singleton "main" (VFunc [] [ICallFunc "shared", IRet])
            let units =
                    [ ("lib.owo", envLib, [], [])
                    , ("main.owo", envMain, [], [BIAll "lib.owo", BIAll "lib.owo"])
                    ]
            case linkWithImports units of
                Left err -> expectationFailure $ show err
                Right (linkedEnv, _) -> do
                    Map.lookup "shared" linkedEnv `shouldBe` Just shared
                    Map.lookup "main" linkedEnv `shouldSatisfy` (/= Nothing)

        it "handles BIAll from unknown files gracefully" $ do
            let envMain = Map.singleton "main" (VFunc [] [IRet])
            let units = [("main.owo", envMain, [], [BIAll "missing.owo"])]
            case linkWithImports units of
                Left err -> expectationFailure $ show err
                Right (linkedEnv, _) -> Map.lookup "main" linkedEnv `shouldSatisfy` (/= Nothing)

        it "detects duplicate definitions across multiple units even before resolving imports" $ do
            let shared = VFunc [] [IRet]
            let helper = VFunc [] [IPush (VInt 2), IRet]
            let envA = Map.singleton "shared" shared
            let envB = Map.fromList [("shared", shared), ("helper", helper)]
            let envMain = Map.singleton "main" (VFunc [] [ICallFunc "shared", IRet])
            let units =
                    [ ("libA.owo", envA, [], [])
                    , ("libB.owo", envB, [], [])
                    , ("main.owo", envMain, [], [])
                    ]
            linkWithImports units
                `shouldBe` Left (DuplicateFunction "shared" "<previous>" "libB.owo")

    describe "Linker - Bytecode programs" $ do
        let mkUnit file env insts = (file, env, insts)
        it "errors on empty bytecode programs" $ do
            linkBytecodePrograms [] `shouldBe` Left EmptyProgram

        it "errors when bytecode has no main" $ do
            let env = Map.singleton "foo" (VFunc [] [IRet])
            linkBytecodePrograms [mkUnit "foo.owo" env []] `shouldBe` Left NoMainFunction

        it "links bytecode units with main" $ do
            let mainFunc = VFunc [] [IRet]
            let env = Map.singleton "main" mainFunc
            case linkBytecodePrograms [mkUnit "main.owo" env []] of
                Left err -> expectationFailure $ show err
                Right (linkedEnv, insts) -> do
                    Map.lookup "main" linkedEnv `shouldBe` Just mainFunc
                    insts `shouldBe` [ICallFunc "main"]

        it "detects duplicate bytecode definitions" $ do
            let func = VFunc [] [IRet]
            let envA = Map.singleton "dup" func
            let envB = Map.singleton "dup" func
            linkBytecodePrograms [mkUnit "a.owo" envA [], mkUnit "b.owo" envB []]
                `shouldBe` Left (DuplicateFunction "dup" "<previous>" "b.owo")

        it "propagates duplicate bytecode errors even when more units remain" $ do
            let mkFunc n = VFunc [] [IPush (VInt n), IRet]
            let envFirst = Map.singleton "foo" (mkFunc 1)
            let envDup = Map.fromList [("foo", mkFunc 2), ("bar", mkFunc 3)]
            let envTail = Map.singleton "main" (mkFunc 4)
            linkBytecodePrograms
                [ mkUnit "first.owo" envFirst []
                , mkUnit "dup.owo" envDup []
                , mkUnit "tail.owo" envTail []
                ]
                `shouldBe` Left (DuplicateFunction "foo" "<previous>" "dup.owo")

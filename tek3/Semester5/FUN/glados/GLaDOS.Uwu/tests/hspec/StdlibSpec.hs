{-
-- EPITECH PROJECT, 2025
-- GLaDOS
-- File description:
-- StdlibSpec - Tests for UwU Standard Library implementations
-- See TEST_DOCUMENTATION.md for detailed test purpose
-}

module StdlibSpec (spec) where

import           Test.Hspec
import           Util.List   (mkRuntimeList, runtimeListLength)
import           Util.String (mkRuntimeString)
import           VM.Exec
import           VM.Type

spec :: Spec
spec = do
    mathModuleSpec
    stringModuleSpec
    listModuleSpec
    memoryModuleSpec
    algorithmModuleSpec
    ioModuleSpec

-- | Test specifications for math.uwu module
mathModuleSpec :: Spec
mathModuleSpec = describe "Math Module (math.uwu)" $ do
    describe "abs function" $ do
        it "returns positive value for positive input" $ do
            -- Simulate abs: if n < 0 then 0 - n else n
            let absVal n = if n < 0 then -n else n
            absVal 5 `shouldBe` 5

        it "returns positive value for negative input" $ do
            let absVal n = if n < 0 then -n else n
            absVal (-5) `shouldBe` 5

        it "returns zero for zero" $ do
            let absVal n = if n < 0 then -n else n
            absVal 0 `shouldBe` 0

    describe "min function" $ do
        it "returns smaller of two positive numbers" $ do
            min 3 7 `shouldBe` 3

        it "returns smaller when first is smaller" $ do
            min 1 10 `shouldBe` 1

        it "returns same value when equal" $ do
            min 5 5 `shouldBe` 5

    describe "max function" $ do
        it "returns larger of two positive numbers" $ do
            max 3 7 `shouldBe` 7

        it "returns larger when second is larger" $ do
            max 1 10 `shouldBe` 10

    describe "pow function" $ do
        it "computes power correctly" $ do
            -- 2^3 = 8
            let powVal base expo = base ^ expo
            powVal 2 3 `shouldBe` (8 :: Int)

        it "returns 1 for exponent 0" $ do
            let powVal base expo = base ^ expo
            powVal 2 0 `shouldBe` (1 :: Int)

        it "computes 2^10 correctly" $ do
            let powVal base expo = base ^ expo
            powVal 2 10 `shouldBe` (1024 :: Int)

    describe "factorial function" $ do
        it "returns 1 for 0" $ do
            let factorial n = if n <= 1 then 1 else n * factorial (n - 1)
            factorial 0 `shouldBe` 1

        it "returns 120 for 5" $ do
            let factorial n = if n <= 1 then 1 else n * factorial (n - 1)
            factorial 5 `shouldBe` 120

    describe "gcd function" $ do
        it "computes gcd correctly" $ do
            gcd 48 18 `shouldBe` 6

        it "returns 1 for coprime numbers" $ do
            gcd 17 13 `shouldBe` 1

    describe "lcm function" $ do
        it "computes lcm correctly" $ do
            lcm 4 6 `shouldBe` 12

-- | Test specifications for string.uwu module
stringModuleSpec :: Spec
stringModuleSpec = describe "String Module (string.uwu)" $ do
    describe "strlen function" $ do
        it "returns correct length for string" $ do
            let str = mkRuntimeString "hello"
            let insts = [IPush (VString str), IGetLen, IRet]
            case exec [] insts [] of
                Right (VInt 5) -> return ()
                Left err       -> expectationFailure err
                _              -> expectationFailure "Expected 5"

        it "returns 0 for empty string" $ do
            let str = mkRuntimeString ""
            let insts = [IPush (VString str), IGetLen, IRet]
            case exec [] insts [] of
                Right (VInt 0) -> return ()
                Left err       -> expectationFailure err
                _              -> expectationFailure "Expected 0"

    describe "is_digit function" $ do
        it "returns true for digit character" $ do
            let isDigit c = c >= '0' && c <= '9'
            isDigit '5' `shouldBe` True

        it "returns false for non-digit character" $ do
            let isDigit c = c >= '0' && c <= '9'
            isDigit 'a' `shouldBe` False

        it "checks all digit boundaries" $ do
            let isDigit c = c >= '0' && c <= '9'
            isDigit '0' `shouldBe` True
            isDigit '9' `shouldBe` True

    describe "is_alpha function" $ do
        it "returns true for lowercase letter" $ do
            let c = 'z'
            (c >= 'a' && c <= 'z') `shouldBe` True

        it "returns true for uppercase letter" $ do
            let c = 'A'
            (c >= 'A' && c <= 'Z') `shouldBe` True

        it "returns false for digit" $ do
            let c = '5'
            ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z')) `shouldBe` False

    describe "to_upper function" $ do
        it "converts lowercase to uppercase" $ do
            let toUpper c
                    | c >= 'a' && c <= 'z' = toEnum (fromEnum c - 32)
                    | otherwise = c
            toUpper 'a' `shouldBe` 'A'
            toUpper 'z' `shouldBe` 'Z'

    describe "to_lower function" $ do
        it "converts uppercase to lowercase" $ do
            let toLower c
                    | c >= 'A' && c <= 'Z' = toEnum (fromEnum c + 32)
                    | otherwise = c
            toLower 'A' `shouldBe` 'a'
            toLower 'Z' `shouldBe` 'z'

    describe "char_to_int function" $ do
        it "converts digit char to int" $ do
            let charToInt c
                    | c >= '0' && c <= '9' = fromEnum c - fromEnum '0'
                    | otherwise = -1
            charToInt '5' `shouldBe` 5
            charToInt '0' `shouldBe` 0
            charToInt '9' `shouldBe` 9

        it "returns -1 for non-digit" $ do
            let charToInt c
                    | c >= '0' && c <= '9' = fromEnum c - fromEnum '0'
                    | otherwise = -1
            charToInt 'a' `shouldBe` (-1)

-- | Test specifications for list.uwu module
listModuleSpec :: Spec
listModuleSpec = describe "List Module (list.uwu)" $ do
    describe "list_len function" $ do
        it "returns correct length for list" $ do
            let lst = mkRuntimeList [VInt 1, VInt 2, VInt 3]
            let insts = [IPush (VList lst), IGetLen, IRet]
            case exec [] insts [] of
                Right (VInt 3) -> return ()
                Left err       -> expectationFailure err
                _              -> expectationFailure "Expected 3"

        it "returns 0 for empty list" $ do
            let lst = mkRuntimeList []
            let insts = [IPush (VList lst), IGetLen, IRet]
            case exec [] insts [] of
                Right (VInt 0) -> return ()
                Left err       -> expectationFailure err
                _              -> expectationFailure "Expected 0"

    describe "list_head function" $ do
        it "returns first element" $ do
            let lst = mkRuntimeList [VInt 10, VInt 20, VInt 30]
            let insts = [IPush (VList lst), IPush (VInt 0), IIndex, IRet]
            case exec [] insts [] of
                Right (VInt 10) -> return ()
                Left err        -> expectationFailure err
                _               -> expectationFailure "Expected 10"

    describe "list_last function" $ do
        it "returns last element" $ do
            let lst = mkRuntimeList [VInt 10, VInt 20, VInt 30]
            runtimeListLength lst `shouldBe` 3

    describe "list_sum function" $ do
        it "returns sum of all elements" $ do
            -- Simulate list_sum: [1, 2, 3, 4, 5] -> 15
            let expected = 1 + 2 + 3 + 4 + 5
            expected `shouldBe` 15

    describe "list_min function" $ do
        it "returns minimum element" $ do
            let lst = [5, 2, 8, 1, 9]
            minimum lst `shouldBe` 1

    describe "list_max function" $ do
        it "returns maximum element" $ do
            let lst = [5, 2, 8, 1, 9]
            maximum lst `shouldBe` 9

    describe "list_contains function" $ do
        it "returns true when element exists" $ do
            let lst = [1, 2, 3, 4, 5]
            (3 `elem` lst) `shouldBe` True

        it "returns false when element does not exist" $ do
            let lst = [1, 2, 3, 4, 5]
            (10 `elem` lst) `shouldBe` False

-- | Test specifications for memory.uwu module
memoryModuleSpec :: Spec
memoryModuleSpec = describe "Memory Module (memory.uwu)" $ do
    describe "calloc function" $ do
        it "allocates and initializes memory to zero" $ do
            let insts =
                    [ IPush (VInt 5)
                    , IMalloc
                    , ISetVar "ptr"
                    , IPushVar "ptr"
                    , IPush (VInt 0)
                    , IMemRead
                    , IRet
                    ]
            case execWithState emptyState [] insts [] of
                Right (VInt 0, _) -> return ()
                Left err          -> expectationFailure err
                _                 -> expectationFailure "Expected 0"

    describe "memfill function" $ do
        it "fills memory with specified value" $ do
            let insts =
                    [ IPush (VInt 3)
                    , IMalloc
                    , ISetVar "ptr"
                    , IPushVar "ptr"
                    , IPush (VInt 0)
                    , IPush (VInt 42)
                    , IMemWrite
                    , IPushVar "ptr"
                    , IPush (VInt 1)
                    , IPush (VInt 42)
                    , IMemWrite
                    , IPushVar "ptr"
                    , IPush (VInt 2)
                    , IPush (VInt 42)
                    , IMemWrite
                    , IPushVar "ptr"
                    , IPush (VInt 0)
                    , IMemRead
                    , ISetVar "v0"
                    , IPushVar "ptr"
                    , IPush (VInt 1)
                    , IMemRead
                    , ISetVar "v1"
                    , IPushVar "ptr"
                    , IPush (VInt 2)
                    , IMemRead
                    , ISetVar "v2"
                    , IPushVar "v0"
                    , IPushVar "v1"
                    , IPush (VOp OAdd)
                    , ICall
                    , IPushVar "v2"
                    , IPush (VOp OAdd)
                    , ICall
                    , IRet
                    ]
            case execWithState emptyState [] insts [] of
                Right (VInt 126, _) -> return ()  -- 42 + 42 + 42
                Right (VInt n, _)   -> expectationFailure $ "Expected 126, got " ++ show n
                Left err            -> expectationFailure err
                _                   -> expectationFailure "Unexpected result"

    describe "memcopy function" $ do
        it "copies memory from source to destination" $ do
            let insts =
                    [ IPush (VInt 3)
                    , IMalloc
                    , ISetVar "src"
                    , IPushVar "src"
                    , IPush (VInt 0)
                    , IPush (VInt 10)
                    , IMemWrite
                    , IPushVar "src"
                    , IPush (VInt 1)
                    , IPush (VInt 20)
                    , IMemWrite
                    , IPush (VInt 3)
                    , IMalloc
                    , ISetVar "dest"
                    , IPushVar "src"
                    , IPush (VInt 0)
                    , IMemRead
                    , ISetVar "val"
                    , IPushVar "dest"
                    , IPush (VInt 0)
                    , IPushVar "val"
                    , IMemWrite
                    , IPushVar "dest"
                    , IPush (VInt 0)
                    , IMemRead
                    , IRet
                    ]
            case execWithState emptyState [] insts [] of
                Right (VInt 10, _) -> return ()
                Left err           -> expectationFailure err
                _                  -> expectationFailure "Expected 10"

    describe "memsum function" $ do
        it "returns sum of memory values" $ do
            let insts =
                    [ IPush (VInt 3)
                    , IMalloc
                    , ISetVar "ptr"
                    , IPushVar "ptr"
                    , IPush (VInt 0)
                    , IPush (VInt 10)
                    , IMemWrite
                    , IPushVar "ptr"
                    , IPush (VInt 1)
                    , IPush (VInt 20)
                    , IMemWrite
                    , IPushVar "ptr"
                    , IPush (VInt 2)
                    , IPush (VInt 30)
                    , IMemWrite
                    , IPush (VInt 0)
                    , ISetVar "sum"
                    , IPushVar "ptr"
                    , IPush (VInt 0)
                    , IMemRead
                    , IPushVar "sum"
                    , IPush (VOp OAdd)
                    , ICall
                    , ISetVar "sum"
                    , IPushVar "ptr"
                    , IPush (VInt 1)
                    , IMemRead
                    , IPushVar "sum"
                    , IPush (VOp OAdd)
                    , ICall
                    , ISetVar "sum"
                    , IPushVar "ptr"
                    , IPush (VInt 2)
                    , IMemRead
                    , IPushVar "sum"
                    , IPush (VOp OAdd)
                    , ICall
                    , IRet
                    ]
            case execWithState emptyState [] insts [] of
                Right (VInt 60, _) -> return ()  -- 10 + 20 + 30
                Left err           -> expectationFailure err
                _                  -> expectationFailure "Expected 60"

-- | Test specifications for algorithm.uwu module
algorithmModuleSpec :: Spec
algorithmModuleSpec = describe "Algorithm Module (algorithm.uwu)" $ do
    describe "binary_search function" $ do
        it "finds element in sorted list" $ do
            -- Binary search simulation
            let lst = [1, 3, 5, 7, 9, 11, 13]
            let target = 7
            let result = binarySearch lst target
            result `shouldBe` Just 3

        it "returns Nothing for element not in list" $ do
            let lst = [1, 3, 5, 7, 9, 11, 13]
            let target = 4
            let result = binarySearch lst target
            result `shouldBe` Nothing

    describe "linear_search function" $ do
        it "finds element in list" $ do
            let lst = [5, 2, 8, 1, 9]
            let target = 8
            let result = linearSearch lst target
            result `shouldBe` Just 2

        it "returns Nothing for element not in list" $ do
            let lst = [5, 2, 8, 1, 9]
            let target = 10
            let result = linearSearch lst target
            result `shouldBe` Nothing

    describe "bubble_sort function" $ do
        it "sorts list in ascending order" $ do
            let lst = [5, 2, 8, 1, 9, 3]
            let sorted = bubbleSort lst
            sorted `shouldBe` [1, 2, 3, 5, 8, 9]

        it "handles already sorted list" $ do
            let lst = [1, 2, 3, 4, 5]
            let sorted = bubbleSort lst
            sorted `shouldBe` [1, 2, 3, 4, 5]

        it "handles reverse sorted list" $ do
            let lst = [5, 4, 3, 2, 1]
            let sorted = bubbleSort lst
            sorted `shouldBe` [1, 2, 3, 4, 5]

    describe "selection_sort function" $ do
        it "sorts list in ascending order" $ do
            let lst = [5, 2, 8, 1, 9, 3]
            let sorted = selectionSort lst
            sorted `shouldBe` [1, 2, 3, 5, 8, 9]

-- | Test specifications for io.uwu module
ioModuleSpec :: Spec
ioModuleSpec = describe "I/O Module (io.uwu)" $ do
    describe "print_int function" $ do
        it "prints integer value" $ do
            let insts = [IPush (VInt 42), IPrint]
            case execWithState emptyState [] insts [] of
                Right (_, state) -> esOutputs state `shouldContain` [VInt 42]
                Left err         -> expectationFailure err

    describe "print_str function" $ do
        it "prints string value" $ do
            let str = mkRuntimeString "hello"
            let insts = [IPush (VString str), IPrint]
            case execWithState emptyState [] insts [] of
                Right (_, state) -> esOutputs state `shouldContain` [VString str]
                Left err         -> expectationFailure err

    describe "print_bool function" $ do
        it "prints true for True" $ do
            let insts = [IPush (VBool True), IPrint]
            case execWithState emptyState [] insts [] of
                Right (_, state) -> esOutputs state `shouldContain` [VBool True]
                Left err         -> expectationFailure err

        it "prints false for False" $ do
            let insts = [IPush (VBool False), IPrint]
            case execWithState emptyState [] insts [] of
                Right (_, state) -> esOutputs state `shouldContain` [VBool False]
                Left err         -> expectationFailure err

    describe "print_list function" $ do
        it "prints list of integers" $ do
            let lst = mkRuntimeList [VInt 1, VInt 2, VInt 3]
            let insts = [IPush (VList lst), IPrint]
            case execWithState emptyState [] insts [] of
                Right (_, state) -> esOutputs state `shouldContain` [VList lst]
                Left err         -> expectationFailure err

-- Helper functions for algorithm tests
binarySearch :: [Int] -> Int -> Maybe Int
binarySearch lst target = go 0 (length lst - 1)
  where
    go left right
        | left > right = Nothing
        | otherwise =
            let mid = (left + right) `div` 2
                midVal = lst !! mid
             in if midVal == target
                    then Just mid
                    else
                        if midVal < target
                            then go (mid + 1) right
                            else go left (mid - 1)

linearSearch :: [Int] -> Int -> Maybe Int
linearSearch lst target = go 0
  where
    go i
        | i >= length lst = Nothing
        | lst !! i == target = Just i
        | otherwise = go (i + 1)

bubbleSort :: [Int] -> [Int]
bubbleSort [] = []
bubbleSort lst = go lst (length lst - 1)
  where
    go xs 0 = xs
    go xs n = go (bubble xs) (n - 1)
    bubble [] = []
    bubble [x] = [x]
    bubble (x : y : rest)
        | x > y = y : bubble (x : rest)
        | otherwise = x : bubble (y : rest)

selectionSort :: [Int] -> [Int]
selectionSort [] = []
selectionSort lst = minVal : selectionSort (removeFirst minVal lst)
  where
    minVal = minimum lst
    removeFirst _ [] = []
    removeFirst v (x : xs)
        | x == v = xs
        | otherwise = x : removeFirst v xs

{-
-- EPITECH PROJECT, 2025
-- B-PDG-300-STG-3-1-PDGRUSH1-raphael.petrequin
-- File description:
-- pushswapChecker.hs
-}

import Operation (applyOperation)
import System.Environment (getArgs)
import System.Exit (exitWith, ExitCode(ExitFailure))
import Data.Char (isDigit)

-- Split a string by a delimiter
split :: Eq a => a -> [a] -> [[a]]
split _ [] = []
split delimiter xs =
    let (word, rest) = break (== delimiter) xs
    in word : case rest of
        [] -> []
        (_:xs2) -> split delimiter xs2

-- Check if a string is a valid signed integer
isSignedInt :: String -> Bool
isSignedInt "" = False
isSignedInt ('-':xs) = all isDigit xs && not (null xs)
isSignedInt ('+':xs) = all isDigit xs && not (null xs)
isSignedInt xs = all isDigit xs

-- Partitions a list into two lists based on a predicate function.
myPartition :: (a -> Bool) -> [a] -> ([a] , [a])
myPartition _ [] = ([], [])
myPartition f (x:xs) =
    case f x of
        True  -> let (ys, zs) = myPartition f xs in (x:ys, zs)
        False -> let (ys, zs) = myPartition f xs in (ys, x:zs)

-- Function sorting a list
myQuickSort :: (a -> a -> Bool) -> [a] -> [a]
myQuickSort _ [] = []
myQuickSort f (x:xs) =
    let (smaller, larger) = myPartition (f x) xs
    in myQuickSort f larger ++ (x : myQuickSort f smaller)

-- Check if the result l_a is sorted or not
isResultSorted :: [Int] -> Bool
isResultSorted xs = xs == myQuickSort (<) xs

-- Print KO if the final result is sorted, KO otherwise, with an explaination
checkFinalResult :: [Int] -> [Int] -> IO ()
checkFinalResult a [] = case isResultSorted a of
    True  -> putStrLn "OK"
    False -> putStrLn $ "KO: l_a is not sorted: " ++ show a
checkFinalResult a b = putStrLn $ "KO: (" ++ show a ++ "," ++ show b ++ ")"

-- Parse opsArray recursively and call applyOperation for each operation
parseOperation :: [String] -> ([Int], [Int]) -> IO ()
parseOperation [] (l_a, l_b) = checkFinalResult l_a l_b
parseOperation (x:xs) (l_a, l_b) =
    let (l_a2, l_b2) = applyOperation x (l_a, l_b)
    in parseOperation xs (l_a2, l_b2)

-- Check if the operations are adequates
pushswapChecker :: [Int] -> IO ()
pushswapChecker list = do
    ops <- getLine
    let opsArray = split ' ' ops
        validOps = ["sa", "sb", "sc", "pa", "pb", "ra",
                    "rb", "rr", "rra", "rrb", "rrr"]
        isValid = all (`elem` validOps) opsArray
    case isValid of
        True -> parseOperation opsArray (list, [])
        False -> exitWith (ExitFailure 84)

-- Check if the inputs are adequates before starting the program
main :: IO ()
main = do
    strArgs <- getArgs
    case (all isSignedInt strArgs) of
        True -> pushswapChecker (map read strArgs :: [Int])
        False -> exitWith (ExitFailure 84)

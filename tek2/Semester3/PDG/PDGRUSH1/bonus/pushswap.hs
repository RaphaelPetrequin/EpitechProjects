{-
-- EPITECH PROJECT, 2025
-- B-PDG-300-STG-3-1-PDGRUSH1-raphael.petrequin
-- File description:
-- pushswap.hs
-}

import Operation (applyOperation)
import System.Environment (getArgs)
import System.Exit (exitWith, ExitCode(ExitFailure))
import Data.Char (isDigit)

-- Helper to check if sorting is done
isFinalState :: ([Int], [Int]) -> Bool
isFinalState (l_a, l_b) = isSorted l_a && null l_b

-- Helpers for decision-making
canMoveToB :: ([Int], [Int]) -> Bool
canMoveToB (l_a, _) = not (null l_a) && l_a /= sorted l_a

canMoveToA :: ([Int], [Int]) -> Bool
canMoveToA (_, l_b) = not (null l_b)

-- Move the smallest element from l_a to l_b
moveToB :: ([Int], [Int]) -> (([Int], [Int]), String)
moveToB (l_a, l_b)
  | head l_a == minimum l_a = (applyOperation "pb" (l_a, l_b), "pb")
  | otherwise = (applyOperation "ra" (l_a, l_b), "ra")

-- Move the top element from l_b back to l_a
moveToA :: ([Int], [Int]) -> (([Int], [Int]), String)
moveToA (l_a, l_b) = (applyOperation "pa" (l_a, l_b), "pa")

-- Check if a list is sorted
isSorted :: [Int] -> Bool
isSorted xs = xs == sorted xs

-- Helper function to sort a list
sorted :: [Int] -> [Int]
sorted = foldr insert []
  where
    insert x [] = [x]
    insert x ys@(y:ys')
      | x <= y    = x : ys
      | otherwise = y : insert x ys'

-- Sort a stack using pushswap operations
pushswap :: [Int] -> [String]
pushswap list = sortStack (list, []) []
  where -- Sort the stack using a series of operations
    sortStack :: ([Int], [Int]) -> [String] -> [String]
    sortStack state ops
      | isFinalState state = reverse ops
      | canMoveToB state   = let (newState, op) = moveToB state
        in sortStack newState (op : ops)
      | canMoveToA state   = let (newState, op) = moveToA state
        in sortStack newState (op : ops)

-- Run the pushswap program
main :: IO ()
main = do
    strArgs <- getArgs
    case all isSignedInt strArgs of
        True ->
            let inputList = map read strArgs :: [Int]
                operations = pushswap inputList
            in mapM_ (putStr . (++ " ")) (init operations) >>
            putStrLn (last operations)
        False -> exitWith (ExitFailure 84)

-- Check if a string is a valid signed integer
isSignedInt :: String -> Bool
isSignedInt "" = False
isSignedInt ('-':xs) = all isDigit xs && not (null xs)
isSignedInt ('+':xs) = all isDigit xs && not (null xs)
isSignedInt xs = all isDigit xs

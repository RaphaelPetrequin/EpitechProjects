{-
-- EPITECH PROJECT, 2025
-- $PROJECT_NAME
-- File description:
-- $DESCRIPTION
-}

import System.Environment (getArgs)
import Data.Char (isDigit)
import System.Exit (exitWith, ExitCode(..))

myElem :: Eq a => a -> [a] -> Bool
myElem _ [] = False
myElem a (x:xs)
    | a == x = True
    | otherwise = myElem a xs

safeDiv :: Int -> Int -> Maybe Int
safeDiv _ 0 = Nothing
safeDiv 0 _ = Nothing
safeDiv x y = Just (x `div` y)

safeNth :: [a] -> Int -> Maybe a
safeNth [] _ = Nothing
safeNth [a] n
    | n < 0 = Nothing
    | n >= length [a] = Nothing
safeNth (a:_) 0 = Just a
safeNth (_:a) n = safeNth a (n - 1)

safeSucc :: Maybe Int -> Maybe Int
safeSucc Nothing = Nothing
safeSucc (Just n)  = Just (n + 1)

myLookup :: Eq a => a -> [(a, b)] -> Maybe b
myLookup _ [] = Nothing
myLookup a ((x, y):xs)
    | a == x = Just y
    | otherwise = myLookup a xs

maybeDo :: (a -> b -> c) -> Maybe a -> Maybe b -> Maybe c
maybeDo _ Nothing _ = Nothing
maybeDo _ _ Nothing = Nothing
maybeDo f (Just a) (Just b) = Just (f a b)

readInt :: String -> Maybe Int
readInt [] = Nothing
readInt ('-':str)
    | all isDigit str = Just (read ('-':str))
readInt str
    | all isDigit str = Just (read str)
readInt _ = Nothing

getLineLength :: IO Int
getLineLength = do
    line <- getLine
    return (length line)

printAndGetLength :: String -> IO Int
printAndGetLength line = putStrLn line >> return (length line)

copyMiddleLine :: Int -> Int -> IO ()
copyMiddleLine _ 0 = return ()
copyMiddleLine length n = putStrLn("|" ++ replicate (length - 2) ' ' ++ "|") >>
                          copyMiddleLine length (n - 1)

printBox :: Int -> IO ()
printBox 1 = putStrLn ("++")
printBox n
  | n <= 0 = return ()
  | otherwise =
        putStrLn ("+" ++ replicate ((n * 2) - 2) '-' ++ "+") >>
        copyMiddleLine (n * 2) (n - 2) >>
        putStrLn ("+" ++ replicate ((n * 2) - 2) '-' ++ "+")

concatLines :: Int -> IO String
concatLines n
    | n <= 0 = return ""
    | otherwise = do
        line <- getLine
        otherline <- concatLines (n - 1)
        return (line ++ otherline)

getInt :: IO (Maybe Int)
getInt = do
    line <- getLine
    return (readInt line)

doOp :: Maybe Int -> String -> Maybe Int -> Maybe Int
doOp _ "%" (Just 0) = Nothing
doOp (Just x) "/" (Just y) = safeDiv x y
doOp (Just x) "%" (Just y) = Just (x `mod` y)
doOp (Just x) "*" (Just y) = Just (x * y)
doOp (Just x) "+" (Just y) = Just (x + y)
doOp (Just x) "-" (Just y) = Just (x - y)
doOp _ _ _ = Nothing

parsing :: [String] -> Maybe Int
parsing [] = Nothing
parsing (x:op:y:[]) = doOp (readInt x) op (readInt y)
parsing _ = Nothing

main :: IO ()
main = do
    args <- getArgs
    case parsing args of
        Nothing ->
            exitWith (ExitFailure 84)
        Just res ->
            print res

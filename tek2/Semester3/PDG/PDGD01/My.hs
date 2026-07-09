{-
-- EPITECH PROJECT, 2025
-- $PROJECT_NAME
-- File description:
-- $DESCRIPTION
-}

mySucc :: Int -> Int
mySucc n = n + 1

myIsNeg :: Int -> Bool
myIsNeg n = n < 0

myAbs :: Int -> Int
myAbs n
    | n < 0 = (-n)
    | otherwise = n

myMin :: Int -> Int -> Int
myMin a b
    | a < b = a
    | otherwise = b

myMax :: Int -> Int -> Int
myMax a b
    | a > b = a
    | otherwise = b

myTuple :: a -> b -> (a , b)
myTuple a b = (a, b)

myTruple :: a -> b -> c -> (a , b , c )
myTruple a b c = (a, b, c)

myFst :: (a, b) -> a
myFst (a, b) = a

mySnd :: (a, b) -> b
mySnd (a, b) = b

mySwap :: (a , b) -> (b, a)
mySwap (a, b) = (b, a)

myHead :: [a] -> a
myHead [] = error "list empty"
myHead (a:_) = a

myTail :: [a] -> [a]
myTail [] = error "list empty"
myTail (_:a) = a

myLength :: [a] -> Int
myLength [] = 0
myLength (_:a) = 1 + myLength a

myNth :: [a] -> Int -> a
myNth [a] n
    | n < 0 = error "int is neg"
    | n >= myLength [a] = error "Index out of bounds"
myNth (a:_) 0 = a
myNth (_:a) n = myNth a (n - 1)

myTake :: Int -> [a] -> [a]
myTake _ [] = []
myTake n _ | n <= 0 = []
myTake n (x:xs) = x : myTake (n - 1) xs

myDrop :: Int -> [a] -> [a]
myDrop _ [] = []
myDrop 0 xs = xs
myDrop n (_:xs)
    | n >= 1 && n <= myLength xs = myDrop (n - 1) xs
    | otherwise = []

myAppend :: [a] -> [a] -> [a]
myAppend [] ys = ys
myAppend (x:xs) ys = x : myAppend xs ys

myReverse :: [a] -> [a]
myReverse [] = []
myReverse (x:xs) = myAppend (myReverse xs) [x]

myInit :: [a] -> [a]
myInit [] = error "list empty"
myInit [_] = []
myInit (x:xs) = x : myInit xs

myLast :: [a] -> a
myLast [] = error "list empty"
myLast [x] = x
myLast (_:xs) = myLast xs

myZip :: [a] -> [b] -> [(a, b)]
myZip [] _ = []
myZip _ [] = []
myZip (x:xs) (y:ys) = (x, y) : myZip xs ys

myUnzip :: [(a, b)] -> ([a], [b])
myUnzip [] = ([], [])
myUnzip ((x, y):xs) = (x:xs1, y:ys1)
    where (xs1, ys1) = myUnzip xs

myMap :: (a -> b) -> [a] -> [b]
myMap _ [] = []
myMap f (x:xs) = f x : myMap f xs

myFilter :: (a -> Bool) -> [a] -> [a]
myFilter _ [] = []
myFilter f (x:xs)
    | f x = x : myFilter f xs
    | otherwise = myFilter f xs

myFoldl :: (b -> a -> b) -> b -> [a] -> b
myFoldl _ b [] = b
myFoldl f b (x:xs) = myFoldl f (f b x) xs

myFoldr :: (a -> b -> b) -> b -> [a] -> b
myFoldr _ b [] = b
myFoldr f b (x:xs) = f x (myFoldr f b xs)

myPartition :: (a -> Bool) -> [a] -> ([a] , [a])
myPartition _ [] = ([], [])
myPartition f (x:xs) = let (ys, zs) = myPartition f xs
                       in if f x then (x:ys, zs)
                                 else (ys, x:zs)

myQuickSort :: (a -> a -> Bool) -> [a] -> [a]
myQuickSort _ [] = []
myQuickSort f (x:xs) =
    let (smaller, larger) = myPartition (f x) xs
    in myAppend (myQuickSort f larger) (x : myQuickSort f smaller)
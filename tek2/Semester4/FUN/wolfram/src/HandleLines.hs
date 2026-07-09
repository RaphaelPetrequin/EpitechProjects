{-
-- EPITECH PROJECT, 2025
-- wolfram
-- File description:
-- HandleLines
-}

module HandleLines (resizeLine, handleMoveFlag) where

cutBegin :: [Char] -> Int -> [Char]
cutBegin line 0 = line
cutBegin line _move = cutBegin (init line) (_move - 1)

moveFlag :: [Char] -> Int -> [Char]
moveFlag line 0 = line
moveFlag line _move = moveFlag (line ++ " ") (_move - 1)

space :: [Char] -> [Char]
space [] = []
space [x, y] = " "
space (x:xs) = x : space xs

handleMoveFlag :: [Char] -> Int -> [Char]
handleMoveFlag line 0 = line
handleMoveFlag line _move
    | _move < 0 = reverse (cutBegin (reverse (space line)) (-_move - 1))
    | _move > 0 = handleMoveFlag (space line) (_move - 1)
handleMoveFlag _ _ = "Will never happend"

resizeLine :: [Char] -> Int -> [Char]
resizeLine line 0 = line
resizeLine line off
    | off < 0 = resizeLine (drop 1 line) (off + 1)
    | otherwise = resizeLine (" " ++ line) (off - 1)

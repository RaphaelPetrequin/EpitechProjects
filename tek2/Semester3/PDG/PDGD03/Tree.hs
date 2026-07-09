{-
-- EPITECH PROJECT, 2024
-- B-PDG-300-STG-3-1-PDGD03-raphael.petrequin
-- File description:
-- Tree.hs
-}

data Tree a = Empty | Node (Tree a) a (Tree a) deriving (Show)

addInTree :: Ord a => a -> Tree a -> Tree a
addInTree value Empty = Node Empty value Empty
addInTree value (Node left v right)
    | value < v  = Node (addInTree value left) v right
    | otherwise  = Node left v (addInTree value right)

instance Functor Tree where
    fmap _ Empty = Empty
    fmap f (Node left val right) = Node (fmap f left) (f val) (fmap f right)

listToTree :: Ord a => [a] -> Tree a
listToTree = foldr addInTree Empty

treeToList :: Tree a -> [a]
treeToList Empty = []
treeToList (Node left val right) = treeToList left ++ [val] ++ treeToList right

treeSort :: Ord a => [a] -> [a]
treeSort = treeToList . listToTree

instance Foldable Tree where
    foldMap _ Empty = mempty
    foldMap f (Node left x right) = foldMap f left `mappend` f x `mappend` foldMap f right

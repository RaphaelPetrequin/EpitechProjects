{-
-- EPITECH PROJECT, 2024
-- B-PDG-300-STG-3-1-PDGD03-raphael.petrequin
-- File description:
-- Game.hs
-}

data Item = Sword | Bow | MagicWand
    deriving (Eq)
instance Show Item where
    show Sword     = "sword"
    show Bow       = "bow"
    show MagicWand = "magic wand"

data Mob = Mummy | Skeleton Item | Witch (Maybe Item)
instance Eq Mob where
    Mummy == Mummy = True
    Mummy == _ = False
    Skeleton item1 == Skeleton item2 = item1 == item2
    Skeleton _ == _ = False
    Witch item1 == Witch item2 = item1 == item2
    Witch _ == _ = False
instance Show Mob where
    show Mummy = "mummy"
    show (Skeleton Bow) = "doomed archer"
    show (Skeleton Sword) = "dead knight"
    show (Skeleton item) = "skeleton holding a " ++ show item
    show (Witch Nothing) = "witch"
    show (Witch (Just MagicWand)) = "sorceress"
    show (Witch (Just item)) = "witch holding a " ++ show item

createMummy :: Mob
createMummy = Mummy

createArcher :: Mob
createArcher = Skeleton Bow

createKnight :: Mob
createKnight = Skeleton Sword

createWitch :: Mob
createWitch = Witch Nothing

createSorceress :: Mob
createSorceress = Witch (Just MagicWand)

create :: String -> Maybe Mob
create "mummy" = Just (createMummy)
create "doomed archer" = Just (createArcher)
create "dead knight" = Just (createKnight)
create "witch" = Just (createWitch)
create "sorceress" = Just (createSorceress)
create _ = Nothing

equip :: Item -> Mob -> Maybe Mob
equip item Mummy = Nothing
equip item (Skeleton _) = Just (Skeleton item)
equip item (Witch _) = Just (Witch (Just item))

class HasItem a where
    getItem :: a -> Maybe Item
    hasItem :: a -> Bool
    hasItem obj = case getItem obj of
        Just _  -> True
        Nothing -> False

-- Implement the HasItem instance for Mob
instance HasItem Mob where
    getItem Mummy = Nothing
    getItem (Skeleton item) = Just item
    getItem (Witch item) = item

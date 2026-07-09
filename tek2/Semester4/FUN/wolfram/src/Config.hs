{-
-- EPITECH PROJECT, 2025
-- wolfram
-- File description:
-- Config
-}

module Config
    (Conf(..)
    ,defaultConf
    ,getRule
    ,getStart
    ,getNumLines
    ,setNumLines
    ,getWindow
    ,getMove
    ) where

data Conf = Conf
  { rule      :: Maybe Int
  , start     :: Int
  , numLines  :: Maybe Int
  , window    :: Int
  , move      :: Int
  } deriving (Show, Eq)

class GetConf a where
  getRule     :: a -> Maybe Int
  getStart    :: a -> Int
  getNumLines :: a -> Maybe Int
  getWindow   :: a -> Int
  getMove     :: a -> Int

instance GetConf Conf where
  getRule     (Conf _rule _ _ _ _)     = _rule
  getStart    (Conf _ _start _ _ _)    = _start
  getNumLines (Conf _ _ _numLines _ _) = _numLines
  getWindow   (Conf _ _ _ _window _)   = _window
  getMove     (Conf _ _ _ _ _move)     = _move

setNumLines :: Conf -> Maybe Int -> Conf
setNumLines conf newNumLines = conf { numLines = newNumLines }

defaultConf :: Conf
defaultConf  = Conf
  { rule     = Nothing
  , start    = 0
  , numLines = Nothing
  , window   = 80
  , move     = 0
  }

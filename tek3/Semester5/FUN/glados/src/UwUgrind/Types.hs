{-
-- EPITECH PROJECT, 2025
-- GLaDOS
-- File description:
-- UwUgrind Types - Core data types for memory debugging
-}

module UwUgrind.Types (
    MemoryEvent (..),
    AllocationInfo (..),
    UwUgrindState (..),
    emptyState,
    UwUgrindReport (..),
    UwUgrindOptions (..),
    defaultOptions,
) where

import qualified Data.Map.Strict as Map
import           Memory.Types    (Address, MemoryError, Size)

data MemoryEvent
    = EvAlloc Address Size Int
    | EvFree Address Int
    | EvRead Address Int Int
    | EvWrite Address Int Int Int
    | EvError MemoryError Int
    deriving (Eq, Show)

data AllocationInfo = AllocationInfo
    { aiAddress    :: Address
    , aiSize       :: Size
    , aiAllocAt    :: Int
    , aiAllocLine  :: Maybe Int -- Source line number (if available)
    , aiFreedAt    :: Maybe Int
    , aiFreeLine   :: Maybe Int -- Source line of free (if available)
    , aiReadCount  :: Int
    , aiWriteCount :: Int
    }
    deriving (Eq, Show)

data UwUgrindState = UwUgrindState
    { ugAllocations  :: Map.Map Address AllocationInfo
    , ugEvents       :: [MemoryEvent]
    , ugErrors       :: [MemoryEvent]
    , ugTotalAllocs  :: Int
    , ugTotalFrees   :: Int
    , ugTotalBytes   :: Size
    , ugPeakBytes    :: Size
    , ugCurrentBytes :: Size
    }
    deriving (Eq, Show)

data UwUgrindReport = UwUgrindReport
    { rpLeakedBlocks :: [AllocationInfo]
    , rpLeakedBytes  :: Size
    , rpTotalAllocs  :: Int
    , rpTotalFrees   :: Int
    , rpTotalBytes   :: Size
    , rpPeakBytes    :: Size
    , rpErrors       :: [MemoryEvent]
    , rpDoubleFrees  :: Int
    , rpUseAfterFree :: Int
    , rpOutOfBounds  :: Int
    , rpNullAccess   :: Int
    }
    deriving (Eq, Show)

data UwUgrindOptions = UwUgrindOptions
    { optVerbose    :: Bool
    , optShowEvents :: Bool
    , optQuiet      :: Bool
    , optLeakCheck  :: Bool
    }
    deriving (Eq, Show)

defaultOptions :: UwUgrindOptions
defaultOptions =
    UwUgrindOptions
        { optVerbose = False
        , optShowEvents = False
        , optQuiet = False
        , optLeakCheck = True
        }

emptyState :: UwUgrindState
emptyState =
    UwUgrindState
        { ugAllocations = Map.empty
        , ugEvents = []
        , ugErrors = []
        , ugTotalAllocs = 0
        , ugTotalFrees = 0
        , ugTotalBytes = 0
        , ugPeakBytes = 0
        , ugCurrentBytes = 0
        }

{-
-- EPITECH PROJECT, 2025
-- Spec.hs
-- File description:
-- HSpec test suite covering the parser, compiler and VM
-}

module Main (main) where

import           Test.Hspec

import qualified ASTSpec           (spec)
import qualified BinarySpec        (spec)
import qualified CompilerSpec      (spec)
import qualified LinkerSpec        (spec)
import qualified MemorySpec        (spec)
import qualified NativeSpec        (spec)
import qualified ParserSpec        (spec)
import qualified UtilListSpec      (spec)
import qualified UtilStringSpec    (spec)
import qualified UwUgrindSpec      (spec)
import qualified VersionSpec       (spec)
import qualified VMBuiltinsSpec    (spec)
import qualified VMIntegrationSpec (spec)
import qualified VMSpec            (spec)
import qualified VMTypeSpec        (spec)

main :: IO ()
main = hspec spec

spec :: Spec
spec = do
    describe "ASTSpec" ASTSpec.spec
    describe "ParserSpec" ParserSpec.spec
    describe "CompilerSpec" CompilerSpec.spec
    describe "VMSpec" VMSpec.spec
    describe "VMTypeSpec" VMTypeSpec.spec
    describe "VMBuiltinsSpec" VMBuiltinsSpec.spec
    describe "VMIntegrationSpec" VMIntegrationSpec.spec
    describe "BinarySpec" BinarySpec.spec
    describe "LinkerSpec" LinkerSpec.spec
    describe "MemorySpec" MemorySpec.spec
    describe "NativeSpec" NativeSpec.spec
    describe "UwUgrindSpec" UwUgrindSpec.spec
    describe "UtilListSpec" UtilListSpec.spec
    describe "UtilStringSpec" UtilStringSpec.spec
    describe "VersionSpec" VersionSpec.spec

{-
-- EPITECH PROJECT, 2025
-- GLaDOS
-- File description:
-- VersionSpec - Tests for Version module
-- See TEST_DOCUMENTATION.md for detailed test purpose
-}

module VersionSpec (spec) where

import qualified Data.ByteString as BS
import           Test.Hspec
import           Version

spec :: Spec
spec = do
    describe "Version - ReleaseInfo" $ do
        it "has version field" $ do
            let info = ReleaseInfo "1.0.0" "GLaDOS" "A language"
            version info `shouldBe` "1.0.0"

        it "has name field" $ do
            let info = ReleaseInfo "1.0.0" "GLaDOS" "A language"
            name info `shouldBe` "GLaDOS"

        it "has description field" $ do
            let info = ReleaseInfo "1.0.0" "GLaDOS" "A language"
            description info `shouldBe` "A language"

    describe "Version - Show instance" $ do
        it "shows ReleaseInfo" $ do
            let info = ReleaseInfo "1.0.0" "GLaDOS" "A language"
            show info `shouldContain` "1.0.0"

        it "shows version in output" $ do
            let info = ReleaseInfo "2.5.3" "MyLang" "Test"
            show info `shouldContain` "2.5.3"

        it "shows name in output" $ do
            let info = ReleaseInfo "1.0.0" "CustomLang" "Description"
            show info `shouldContain` "CustomLang"

        it "shows description in output" $ do
            let info = ReleaseInfo "1.0.0" "Lang" "Important description"
            show info `shouldContain` "description"

    describe "Version - Eq instance" $ do
        it "compares equal ReleaseInfo" $ do
            let info1 = ReleaseInfo "1.0.0" "GLaDOS" "A language"
                info2 = ReleaseInfo "1.0.0" "GLaDOS" "A language"
            info1 `shouldBe` info2

        it "compares different ReleaseInfo" $ do
            let info1 = ReleaseInfo "1.0.0" "GLaDOS" "A language"
                info2 = ReleaseInfo "2.0.0" "GLaDOS" "A language"
            info1 `shouldNotBe` info2

        it "different version makes not equal" $ do
            let info1 = ReleaseInfo "1.0.0" "Lang" "Desc"
                info2 = ReleaseInfo "1.0.1" "Lang" "Desc"
            (info1 /= info2) `shouldBe` True

        it "different name makes not equal" $ do
            let info1 = ReleaseInfo "1.0.0" "Lang1" "Desc"
                info2 = ReleaseInfo "1.0.0" "Lang2" "Desc"
            (info1 /= info2) `shouldBe` True

        it "different description makes not equal" $ do
            let info1 = ReleaseInfo "1.0.0" "Lang" "Desc1"
                info2 = ReleaseInfo "1.0.0" "Lang" "Desc2"
            (info1 /= info2) `shouldBe` True

        it "same versions are equal" $ do
            let v1 = ReleaseInfo "3.2.1" "Test" "Testing"
                v2 = ReleaseInfo "3.2.1" "Test" "Testing"
            v1 `shouldBe` v2

        it "inequality operator works correctly" $ do
            let v1 = ReleaseInfo "1.0" "A" "Desc"
                v2 = ReleaseInfo "1.0" "A" "Desc"
            (v1 == v2) `shouldBe` True

        it "various version numbers compare correctly" $ do
            let v1 = ReleaseInfo "0.0.1" "Lang" "X"
                v2 = ReleaseInfo "0.0.1" "Lang" "X"
                v3 = ReleaseInfo "1.0.0" "Lang" "X"
            (v1 == v2) `shouldBe` True
            (v1 /= v3) `shouldBe` True

    describe "Version - Constants" $ do
        it "has valid format version" $ do
            let fmtVer = getFormatVersion (ReleaseInfo "0.1.0" "GLaDOS" "A language")
            fmtVer `shouldSatisfy` (> 0)

        it "has valid magic number" $ do
            let magic = getMagicNumber
            BS.length magic `shouldBe` 4 -- ELF magic is 4 bytes
        it "format version for 1.0.0 is 16" $ do
            getFormatVersion (ReleaseInfo "1.0.0" "Lang" "Desc") `shouldBe` 16

        it "format version for 0.1.0 is 1" $ do
            getFormatVersion (ReleaseInfo "0.1.0" "Lang" "Desc") `shouldBe` 1

        it "format version for 2.5.0 is 37" $ do
            getFormatVersion (ReleaseInfo "2.5.0" "Lang" "Desc") `shouldBe` 37

        it "format version for 0.0.0 is 0" $ do
            getFormatVersion (ReleaseInfo "0.0.0" "Lang" "Desc") `shouldBe` 0

        it "format version for invalid version defaults to 1" $ do
            getFormatVersion (ReleaseInfo "invalid" "Lang" "Desc") `shouldBe` 1

        it "format version for partial version defaults to 1" $ do
            getFormatVersion (ReleaseInfo "1.0" "Lang" "Desc") `shouldBe` 1

        it "magic number is GLAD bytes" $ do
            getMagicNumber `shouldBe` BS.pack [0x47, 0x4C, 0x41, 0x44]

        it "magic number starts with G (0x47)" $ do
            BS.head getMagicNumber `shouldBe` 0x47

        it "versions with higher minor versions have higher format version" $ do
            let v1 = getFormatVersion (ReleaseInfo "1.0.0" "L" "D")
            let v2 = getFormatVersion (ReleaseInfo "1.5.0" "L" "D")
            v2 `shouldSatisfy` (> v1)

        it "versions with higher major versions have higher format version" $ do
            let v1 = getFormatVersion (ReleaseInfo "1.0.0" "L" "D")
            let v2 = getFormatVersion (ReleaseInfo "2.0.0" "L" "D")
            v2 `shouldSatisfy` (> v1)

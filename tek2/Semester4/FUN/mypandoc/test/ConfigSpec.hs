{-
-- EPITECH PROJECT, 2025
-- pandoc
-- File description:
-- ConfigSpec
-}

module ConfigSpec (spec) where

import Test.Hspec
import Config(Format(..)
    , Options(..)
    , Document(..)
    , Header(..)
    , Content(..)
    , Item(..))

spec :: Spec
spec = do
  describe "Config" $ do
    it "valid formats" $ do
        let xmlFormat = XML
        let jsonFormat = JSON
        let markdownFormat = Markdown
        xmlFormat `shouldBe` XML
        jsonFormat `shouldBe` JSON
        markdownFormat `shouldBe` Markdown
    it "Compare formats" $ do
        let xmlFormat = XML
        let xmlFormat2 = XML
        let jsonFormat = JSON
        let jsonFormat2 = JSON
        let markdownFormat = Markdown
        let markdownFormat2 = Markdown
        
        xmlFormat `shouldBe` xmlFormat2
        xmlFormat `shouldNotBe` jsonFormat
        xmlFormat `shouldNotBe` markdownFormat
        jsonFormat `shouldBe` jsonFormat2
        jsonFormat `shouldNotBe` xmlFormat
        jsonFormat `shouldNotBe` markdownFormat
        markdownFormat `shouldBe` markdownFormat2
        markdownFormat `shouldNotBe` xmlFormat
        markdownFormat `shouldNotBe` jsonFormat
    
    it "Compare Show formats" $ do
        let xmlFormat = XML
        let jsonFormat = JSON
        let markdownFormat = Markdown
        
        show xmlFormat `shouldBe` "XML"
        show xmlFormat `shouldNotBe` "JSON"
        show xmlFormat `shouldNotBe` "Markdown"
        show jsonFormat `shouldBe` "JSON"
        show jsonFormat `shouldNotBe` "XML"
        show jsonFormat `shouldNotBe` "Markdown"
        show markdownFormat `shouldBe` "Markdown"
        show markdownFormat `shouldNotBe` "XML"
        show markdownFormat `shouldNotBe` "JSON"
    
    it "valid Options" $ do
        let options = Options
                { iFile = "test/examples/syntaxe.xml"
                , oFormat = XML
                , oFile = Just "outputFile.txt"
                , iFormat = Just XML
                }
        options `shouldBe` Options
            { iFile = "test/examples/syntaxe.xml"
            , oFormat = XML
            , oFile = Just "outputFile.txt"
            , iFormat = Just XML
            }
    it "show Options" $ do
        let options = Options
                { iFile = "test/examples/syntaxe.xml"
                , oFormat = XML
                , oFile = Just "outputFile.txt"
                , iFormat = Just XML
                }
        show options `shouldBe` "Options {iFile = \"test/examples/syntaxe.xml\", oFormat = XML, oFile = Just \"outputFile.txt\", iFormat = Just XML}"
        show options `shouldNotBe` "Options {iFile = \"test/examples/syntaxe.json\", oFormat = JSON, oFile = Just \"outputFile.txt\", iFormat = Just JSON}"

    it "eq Options" $ do
        let options1 = Options
                { iFile = "test/examples/syntaxe.xml"
                , oFormat = XML
                , oFile = Just "outputFile.txt"
                , iFormat = Just XML
                }
        let options2 = Options
                { iFile = "test/examples/syntaxe.json"
                , oFormat = JSON
                , oFile = Just "temp.txt"
                , iFormat = Just JSON
                }
        let options3 = Options
                { iFile = "test/examples/syntaxe.xml"
                , oFormat = XML
                , oFile = Just "outputFile.txt"
                , iFormat = Just XML
                }
        let options4 = Options
                { iFile = "test/examples/syntaxe.json"
                , oFormat = JSON
                , oFile = Just "outputFile.txt"
                , iFormat = Just XML
                }
        oFormat options4 `shouldNotBe` oFormat options1
        oFormat options4 `shouldBe` oFormat options2
        oFile options4 `shouldBe` oFile options1
        oFile options4 `shouldNotBe` oFile options2
        options1 `shouldNotBe` options2
        options1 `shouldBe` options1
        options1 `shouldBe` options3

    it "valid Header" $ do
        let header = Header
                { title = "test"
                , author = Just "author"
                , date = Just "2025-10-01"
                }
        header `shouldBe` Header
            { title = "test"
            , author = Just "author"
            , date = Just "2025-10-01"
            }

    it "eq Header" $ do
        let header1 = Header
                { title = "test"
                , author = Just "author"
                , date = Just "2025-10-01"
                }
        let header2 = Header
                { title = "test"
                , author = Just "author"
                , date = Just "2025-10-02"
                }
        let header3 = Header
                { title = "test"
                , author = Just "author"
                , date = Just "2025-10-01"
                }
        header1 `shouldNotBe` header2
        header1 `shouldBe` header3

    it "show Header" $ do
        let header = Header
                { title = "test"
                , author = Just "author"
                , date = Just "2025-10-01"
                }
        show header `shouldBe` "Header {title = \"test\", author = Just \"author\", date = Just \"2025-10-01\"}"
        show header `shouldNotBe` "Header {title = \"test\", author = Just \"author\", date = Just \"2025-10-02\"}"
    
    it "Compare header properties" $ do
        let header = Header
                { title = "test"
                , author = Just "author"
                , date = Just "2025-10-01"
                }
        title header `shouldBe` "test"
        author header `shouldBe` Just "author"
        date header `shouldBe` Just "2025-10-01"
        title header `shouldNotBe` "test2"
        author header `shouldNotBe` Just "author2"
        date header `shouldNotBe` Just "2025-10-02"
    
    it "show item" $ do
        let item = Item [TextElement "Hello, World!"]
        show item `shouldBe` "Item [TextElement \"Hello, World!\"]"
        show item `shouldNotBe` "Item [Italic \"Hello, World!\"]"
        let item2 = Item [Italic "Hello, World!"]
        show item2 `shouldBe` "Item [Italic \"Hello, World!\"]"
        show item2 `shouldNotBe` "Item [TextElement \"Hello, World!\"]"
        let item3 = Item [Bold "Hello, World!"]
        show item3 `shouldBe` "Item [Bold \"Hello, World!\"]"
        show item3 `shouldNotBe` "Item [TextElement \"Hello, World!\"]"
    
    it "show content" $ do
        let content = TextElement "Hello, World!"
        show content `shouldBe` "TextElement \"Hello, World!\""
        show content `shouldNotBe` "Italic \"Hello, World!\""
        let italicContent = Italic "Hello, World!"
        show italicContent `shouldBe` "Italic \"Hello, World!\""
        show italicContent `shouldNotBe` "TextElement \"Hello, World!\""
        let boldContent = Bold "Hello, World!"
        show boldContent `shouldBe` "Bold \"Hello, World!\""
        show boldContent `shouldNotBe` "TextElement \"Hello, World!\""

    it "show document" $ do
        let header = Header
                { title = "test"
                , author = Just "author"
                , date = Just "2025-10-01"
                }
        let content = TextElement "Hello, World!"
        let document = Document header [content]
        show document `shouldBe` "Document (Header {title = \"test\", author = Just \"author\", date = Just \"2025-10-01\"}) [TextElement \"Hello, World!\"]"
        show document `shouldNotBe` "Document (Header {title = \"test\", author = Just \"author\", date = Just \"2025-10-02\"}) [TextElement \"Hello, World!\"]"
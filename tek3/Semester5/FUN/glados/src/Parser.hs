{-
-- EPITECH PROJECT, 2025
-- bsglodas
-- File description:
-- Custom Parser Implementation (no Parsec dependency)
-}

module Parser (parseWithImportsAndCallFilename, ParseError (..)) where

import           Control.Applicative (Alternative (..))
import           Data.Char           (isAlpha, isAlphaNum, isDigit, isSpace)
import           Data.List           (isPrefixOf)

import           AST

------------------------------------------------------------
-- PARSER TYPE & BASIC DEFINITIONS
------------------------------------------------------------

data ParseError = ParseError
    { _peMessage  :: String
    , _peFilename :: String
    , _peLine     :: Int
    , _peColumn   :: Int
    }
    deriving (Eq)

instance Show ParseError where
    show = formatParseError

formatParseError :: ParseError -> String
formatParseError (ParseError msg file line col) =
    file ++ ":" ++ show line ++ ":" ++ show col ++ ": error: " ++ msg

newtype Parser a = Parser {runParser :: String -> Int -> Either ParseError (a, String, Int)}

instance Functor Parser where
    fmap f (Parser p) = Parser $ \s pos -> case p s pos of
        Right (a, s', pos') -> Right (f a, s', pos')
        Left err            -> Left err

instance Applicative Parser where
    pure a = Parser $ \s pos -> Right (a, s, pos)
    (Parser pf) <*> (Parser pa) = Parser $ \s pos -> case pf s pos of
        Right (f, s', pos') -> case pa s' pos' of
            Right (a, s'', pos'') -> Right (f a, s'', pos'')
            Left err              -> Left err
        Left err -> Left err

instance Monad Parser where
    (Parser p) >>= f = Parser $ \s pos -> case p s pos of
        Right (a, s', pos') -> runParser (f a) s' pos'
        Left err            -> Left err

instance Alternative Parser where
    empty = Parser $ \_ _ -> Left (ParseError "No parse" "<unknown>" 0 0)
    (Parser p1) <|> (Parser p2) = Parser $ \s pos -> case p1 s pos of
        Right result -> Right result
        Left _       -> p2 s pos

-- Helper to convert position to line/column for error messages
calcLineCol :: String -> Int -> (Int, Int)
calcLineCol s pos = go s pos (1 :: Int) (1 :: Int)
  where
    go _ 0 l _             = (l, 1)
    go [] _ l _            = (l, 1)
    go ('\n' : rest) p l _ = go rest (p - 1) (l + 1) 1
    go (_ : rest) p l c    = go rest (p - 1) l (c + 1)

-- Check if at end of file
eof :: Parser ()
eof = Parser $ \s pos ->
    if pos >= length s
        then Right ((), s, pos)
        else
            let (line, col) = calcLineCol s pos
             in Left (ParseError "Expected EOF" "<unknown>" line col)

-- Parse a specific character
char :: Char -> Parser Char
char c = Parser $ \s pos ->
    if pos < length s && s !! pos == c
        then Right (c, s, pos + 1)
        else Left (ParseError ("Expected '" ++ [c] ++ "'") "<unknown>" 0 0)

-- Parse any character
anyChar :: Parser Char
anyChar = Parser $ \s pos ->
    if pos < length s
        then Right (s !! pos, s, pos + 1)
        else Left (ParseError "Unexpected EOF" "<unknown>" 0 0)

-- Parse a specific string
string :: String -> Parser String
string str = Parser $ \s pos ->
    if pos + length str <= length s && str `isPrefixOf` drop pos s
        then Right (str, s, pos + length str)
        else Left (ParseError ("Expected \"" ++ str ++ "\"") "<unknown>" 0 0)
pMany :: Parser a -> Parser [a]
pMany p = pMany' []
  where
    pMany' acc = (p >>= \a -> pMany' (a : acc)) <|> pure (reverse acc)

-- Parse one or more occurrences
pMany1 :: Parser a -> Parser [a]
pMany1 p = do
    a <- p
    as <- pMany p
    return (a : as)

-- Optional parser
optional :: Parser a -> Parser (Maybe a)
optional p = (Just <$> p) <|> pure Nothing

-- Parse with separator
sepBy :: Parser a -> Parser sep -> Parser [a]
sepBy p sep = sepBy' []
  where
    sepBy' acc =
        ( do
            a <- p
            ( do
                    _ <- sep
                    sepBy' (a : acc)
                )
                <|> pure (reverse (a : acc))
        )
            <|> pure (reverse acc)

sepBy1 :: Parser a -> Parser sep -> Parser [a]
sepBy1 p sep = do
    a <- p
    as <- many (sep >> p)
    return (a : as)

-- Choice between parsers
choice :: [Parser a] -> Parser a
choice []       = empty
choice (p : ps) = p <|> choice ps

-- Try parsing, return empty on failure
try :: Parser a -> Parser a
try (Parser p) = Parser $ \s pos -> case p s pos of
    Right result -> Right result
    Left _       -> Left (ParseError "Parse failed" "<input>" 0 0)

-- Lookahead without consuming
lookAhead :: Parser a -> Parser a
lookAhead (Parser p) = Parser $ \s pos -> case p s pos of
    Right (a, _, _) -> Right (a, s, pos)
    Left err        -> Left err

-- Parse until condition
manyTill :: Parser a -> Parser end -> Parser [a]
manyTill p end = many' []
  where
    many' acc = (end >> pure (reverse acc)) <|> (p >>= \a -> many' (a : acc))

-- Parse newline
newline :: Parser Char
newline = char '\n'

-- Parse space
space :: Parser Char
space = Parser $ \s pos ->
    if pos < length s && isSpace (s !! pos)
        then Right (s !! pos, s, pos + 1)
        else Left (ParseError "Expected space" "<input>" 0 0)

-- Parse zero or more spaces
spaces :: Parser ()
spaces = pMany space >> pure ()

-- Parse digit
digit :: Parser Char
digit = Parser $ \s pos ->
    if pos < length s && isDigit (s !! pos)
        then Right (s !! pos, s, pos + 1)
        else Left (ParseError "Expected digit" "<input>" 0 0)

-- Parse letter
letter :: Parser Char
letter = Parser $ \s pos ->
    if pos < length s && isAlpha (s !! pos)
        then Right (s !! pos, s, pos + 1)
        else Left (ParseError "Expected letter" "<input>" 0 0)

-- Parse alphanumeric
alphaNum :: Parser Char
alphaNum = Parser $ \s pos ->
    if pos < length s && isAlphaNum (s !! pos)
        then Right (s !! pos, s, pos + 1)
        else Left (ParseError "Expected alphanumeric" "<input>" 0 0)

-- Skip many
skipMany :: Parser a -> Parser ()
skipMany p = many p >> pure ()

-- Skip one or more
skipMany1 :: Parser a -> Parser ()
skipMany1 p = pMany1 p >> pure ()

------------------------------------------------------------
-- COMMENT & WHITESPACE PARSING
------------------------------------------------------------

spacesOrComments :: Parser ()
spacesOrComments = skipMany (spaceChunk <|> singleComment <|> multiComment)
  where
    spaceChunk = skipMany1 space

    -- single-line comment: >.<
    singleComment = do
        _ <- string ">.<"
        skipMany
            ( Parser $ \s pos ->
                if pos < length s && s !! pos /= '\n'
                    then Right ((), s, pos + 1)
                    else Left (ParseError "End of comment" "<unknown>" 0 0)
            )
        _ <- optional newline
        pure ()

    -- multi-line comment: <.< ... >.>
    multiComment = do
        _ <- string "<.<"
        _ <- manyTill anyChar (string ">.>")
        pure ()

lexeme :: Parser a -> Parser a
lexeme p = spacesOrComments *> p <* spacesOrComments

------------------------------------------------------------
-- TOP LEVEL PARSER
------------------------------------------------------------

parseWithImportsAndCallFilename :: String -> String -> Either ParseError ([Import], [Function], [Stmt])
parseWithImportsAndCallFilename filename input = case runParser pFunctionsWithImportsAndStatements input 0 of
    Right ((imports, funcs, stmts), _, _) -> Right (imports, funcs, stmts)
    Left (ParseError msg _ line col) ->
        Left (ParseError msg filename line col)

pFunctionsWithImportsAndStatements :: Parser ([Import], [Function], [Stmt])
pFunctionsWithImportsAndStatements = do
    spacesOrComments
    imports <- many (pImport <* spacesOrComments)
    funcs <- many (pFunction <* spacesOrComments)
    stmts <- many (pStmt <* spacesOrComments)
    spacesOrComments
    _ <- eof
    return (imports, funcs, stmts)

------------------------------------------------------------
-- IMPORT PARSER
------------------------------------------------------------

pImport :: Parser Import
pImport = do
    _ <- string "bring"
    spaces
    functions <- pImportFunctions
    spacesOrComments
    _ <- string "from"
    spaces
    path <- pFilePath
    return $ case functions of
        Left ()     -> ImportAll path
        Right funcs -> ImportSpecific funcs path

pImportFunctions :: Parser (Either () [String])
pImportFunctions =
    try (string "*" >> pure (Left ())) <|> (Right <$> sepBy1 pIdentifier (lexeme (char ',')))

pFilePath :: Parser String
pFilePath = pMany1 (alphaNum <|> char '.' <|> char '/' <|> char '_' <|> char '-')

------------------------------------------------------------
-- FUNCTION PARSER
------------------------------------------------------------

pFunction :: Parser Function
pFunction = do
    _ <- string "fun"
    spaces
    name <- pIdentifier
    spaces
    params <- lexeme pParams
    _ <- string "->"
    spaces
    retType <- pType
    spacesOrComments
    body <- many pStmt
    _ <- string "nofun"
    return $ Function name params retType body

------------------------------------------------------------
-- STATEMENTS
------------------------------------------------------------

pStmt :: Parser Stmt
pStmt = lexeme $ do
    _ <- char '~'
    spacesOrComments
    choice
        [ try pLoopWhile
        , try pLoopForEach
        , try pLoopFor
        , try pIf
        , try pPush
        , try pFree
        , try pMemWrite
        , try pAssign
        , try pShow
        , try pStop
        , try pSkip
        , pExprStmt
        ]

-- loop if condition ... noloop
pLoopWhile :: Parser Stmt
pLoopWhile = do
    _ <- string "loop"
    spacesOrComments
    _ <- string "if"
    spacesOrComments
    cond <- pExpr
    spacesOrComments
    stmts <- manyTill pStmt (try pLoopEnd)
    return $ SLoopWhile cond stmts

-- loop var from start to end ... noloop
pLoopFor :: Parser Stmt
pLoopFor = do
    _ <- string "loop"
    spacesOrComments
    varName <- pIdentifier
    spacesOrComments
    _ <- string "from"
    spacesOrComments
    start <- pExpr
    spacesOrComments
    _ <- string "to"
    spacesOrComments
    end <- pExpr
    spacesOrComments
    stmts <- manyTill pStmt (try pLoopEnd)
    return $ SLoopFor varName start end stmts

-- loop each var in expr ... noloop
pLoopForEach :: Parser Stmt
pLoopForEach = do
    _ <- string "loop"
    spacesOrComments
    _ <- string "each"
    spacesOrComments
    varName <- pIdentifier
    spacesOrComments
    _ <- string "in"
    spacesOrComments
    collection <- pExpr
    spacesOrComments
    stmts <- manyTill pStmt (try pLoopEnd)
    return $ SLoopForEach varName collection stmts

pKeywordWithOptionalTilde :: String -> Parser ()
pKeywordWithOptionalTilde kw = do
    spacesOrComments
    _ <- optional (try (char '~' >> spacesOrComments))
    _ <- string kw
    return ()

pLoopEnd :: Parser ()
pLoopEnd = do
    pKeywordWithOptionalTilde "noloop"
    spacesOrComments
    return ()

-- if cond ... else if cond ... else ... noif
pIf :: Parser Stmt
pIf = do
    _ <- string "if"
    spaces
    cond <- pExpr
    spacesOrComments
    stmtsThen <- manyTill pStmt (lookAhead (try pElseIfHead <|> try pElseHead <|> try pEndIfHead))
    elseIfChains <- many (try pElseIfBlock)
    stmtsElse <- optional $ do
        pElseHead
        spacesOrComments
        manyTill pStmt (lookAhead (try pEndIfHead))
    pEndIfHead
    return $ SIf cond stmtsThen elseIfChains stmtsElse
  where
    pElseHead = pKeywordWithOptionalTilde "else"
    pElifHead = pKeywordWithOptionalTilde "elif"
    pEndIfHead = pKeywordWithOptionalTilde "noif"
    pElseIfHead =
        try pElifHead
            <|> try
                ( do
                    _ <- pElseHead
                    spacesOrComments
                    _ <- string "if"
                    return ()
                )
    pElseIfBlock = do
        _ <- pElseIfHead
        spaces
        cond <- pExpr
        spacesOrComments
        stmts <- manyTill pStmt (lookAhead (try pElseIfHead <|> try pElseHead <|> try pEndIfHead))
        return (cond, stmts)

-- variable definition or compound assignment
pAssign :: Parser Stmt
pAssign = try pCompoundAssign <|> try pVariableAssign <|> pReassign

-- a += 1, a -= 2, etc.
pCompoundAssign :: Parser Stmt
pCompoundAssign = do
    var <- pIdentifier
    spaces
    compOp <- pCompoundOp
    spaces
    SCompoundAssign compOp var <$> pExpr

-- int a = 5
pVariableAssign :: Parser Stmt
pVariableAssign = do
    t <- pType
    spaces
    var <- pIdentifier
    spaces
    _ <- char '='
    spaces
    SAssign t var <$> pExpr

pReassign :: Parser Stmt
pReassign = do
    var <- pIdentifier
    spacesOrComments
    _ <- char '='
    spacesOrComments
    SAssign TNothing var <$> pExpr

pCompoundOp :: Parser CompoundOp
pCompoundOp =
    choice
        [ string "+=" >> pure OpPlusEq
        , string "-=" >> pure OpMinusEq
        , string "*=" >> pure OpMulEq
        , string "/=" >> pure OpDivEq
        , string "%=" >> pure OpModEq
        ]

-- push <expr>
pPush :: Parser Stmt
pPush = do
    _ <- string "push"
    spaces
    SPush <$> pExpr

-- fwee <ptr>
pFree :: Parser Stmt
pFree = do
    _ <- string "fwee"
    spaces
    _ <- char '('
    spacesOrComments
    ptr <- pExpr
    spacesOrComments
    _ <- char ')'
    return $ SFree ptr

-- memwwite(ptr, offset, value)
pMemWrite :: Parser Stmt
pMemWrite = do
    _ <- string "memwwite"
    spaces
    _ <- char '('
    spacesOrComments
    ptr <- pExpr
    spacesOrComments
    _ <- char ','
    spacesOrComments
    offset <- pExpr
    spacesOrComments
    _ <- char ','
    spacesOrComments
    val <- pExpr
    spacesOrComments
    _ <- char ')'
    return $ SMemWrite ptr offset val

-- show <expr>
pShow :: Parser Stmt
pShow = do
    _ <- string "show"
    spaces
    SShow <$> pExpr

-- stop statement
pStop :: Parser Stmt
pStop = string "stop" >> pure SStop

-- skip statement
pSkip :: Parser Stmt
pSkip = string "skip" >> pure SSkip

-- expression statement
pExprStmt :: Parser Stmt
pExprStmt = SExpr <$> pExpr

------------------------------------------------------------
-- EXPRESSIONS
------------------------------------------------------------

pExpr :: Parser Expr
pExpr = pLogicalOr

-- Logical OR: ||
pLogicalOr :: Parser Expr
pLogicalOr = do
    left <- pLogicalAnd
    rest left
  where
    rest left =
        ( do
            _ <- lexeme (string "||")
            right <- pLogicalAnd
            rest (EBinOp OOr left right)
        )
            <|> pure left

-- Logical AND: &&
pLogicalAnd :: Parser Expr
pLogicalAnd = do
    left <- pComparison
    rest left
  where
    rest left =
        ( do
            _ <- lexeme (string "&&")
            right <- pComparison
            rest (EBinOp OAnd left right)
        )
            <|> pure left

-- Comparison: <, >, <=, >=, ==, !=
pComparison :: Parser Expr
pComparison = do
    left <- pAdditive
    rest left
  where
    rest left =
        ( do
            op <- lexeme pCompOp
            right <- pAdditive
            rest (EBinOp op left right)
        )
            <|> pure left

pCompOp :: Parser Operator
pCompOp =
    choice
        [ try (string "<=") >> pure OLessEq
        , try (string ">=") >> pure OGreaterEq
        , try (string "==") >> pure OEq
        , try (string "!=") >> pure ONotEq
        , try (string "<") >> pure OLess
        , try (string ">") >> pure OGreater
        ]

-- Addition and subtraction: +, -
pAdditive :: Parser Expr
pAdditive = do
    left <- pMultiplicative
    rest left
  where
    rest left =
        ( do
            op <- lexeme pAddOp
            right <- pMultiplicative
            rest (EBinOp op left right)
        )
            <|> pure left

pAddOp :: Parser Operator
pAddOp =
    choice
        [ char '+' >> pure OAdd
        , char '-' >> pure OSub
        ]

-- Multiplication, division, modulo: *, /, %
pMultiplicative :: Parser Expr
pMultiplicative = do
    left <- pUnary
    rest left
  where
    rest left =
        ( do
            op <- lexeme pMulOp
            right <- pUnary
            rest (EBinOp op left right)
        )
            <|> pure left

pMulOp :: Parser Operator
pMulOp =
    choice
        [ char '*' >> pure OMul
        , char '/' >> pure ODiv
        , char '%' >> pure OMod
        ]

-- Unary operators: -, !, ++, --
pUnary :: Parser Expr
pUnary = try pUnaryOp <|> pPostfix
  where
    pUnaryOp =
        choice
            [ char '-' >> spacesOrComments >> EUnaryOp UNeg <$> pUnary
            , char '!' >> spacesOrComments >> EUnaryOp UNot <$> pUnary
            ]

-- Postfix operators: ++, --
pPostfix :: Parser Expr
pPostfix = do
    expr <- pPrimary
    indexedExpr <- applyIndexes expr
    postOp <- optional (try pPostfixOp)
    return $ case postOp of
        Just op -> EUnaryOp op indexedExpr
        Nothing -> indexedExpr
  where
    applyIndexes acc = do
        mIdx <- optional (try pIndexAccess)
        case mIdx of
            Just idxExpr -> applyIndexes (EIndex acc idxExpr)
            Nothing      -> return acc

    pIndexAccess = do
        _ <- char '['
        spacesOrComments
        idxExpr <- pExpr
        spacesOrComments
        _ <- char ']'
        return idxExpr

    pPostfixOp =
        choice
            [ try pPlusStreak
            , try pMinusStreak
            ]

    pPlusStreak = do
        _ <- string "++"
        extra <- pMany (char '+')
        let total = 2 + length extra
        return $ UPostInc (total - 1)

    pMinusStreak = do
        _ <- string "--"
        extra <- pMany (char '-')
        let total = 2 + length extra
        return $ UPostDec (total - 1)

-- Primary expressions
pPrimary :: Parser Expr
pPrimary =
    lexeme $
        choice
            [ try pMalloc
            , try pMemRead
            , try pMemSize
            , try pFunctionCall
            , try pBoolLiteral
            , try pChar
            , try pString
            , try pList
            , try pFloatLiteral
            , EInt <$> pIntLiteral
            , try pParenExpr
            , EVar <$> pIdentifier
            ]
  where
    pParenExpr = char '(' >> spacesOrComments >> pExpr <* spacesOrComments <* char ')'

-- Memory allocation: mawwoc(size)
pMalloc :: Parser Expr
pMalloc = do
    _ <- string "mawwoc"
    spaces
    _ <- char '('
    spacesOrComments
    size <- pExpr
    spacesOrComments
    _ <- char ')'
    return $ EMalloc size

-- Memory read: memwead(ptr, offset)
pMemRead :: Parser Expr
pMemRead = do
    _ <- string "memwead"
    spaces
    _ <- char '('
    spacesOrComments
    ptr <- pExpr
    spacesOrComments
    _ <- char ','
    spacesOrComments
    offset <- pExpr
    spacesOrComments
    _ <- char ')'
    return $ EMemRead ptr offset

-- Memory size: memsizew(ptr)
pMemSize :: Parser Expr
pMemSize = do
    _ <- string "memsizew"
    spaces
    _ <- char '('
    spacesOrComments
    ptr <- pExpr
    spacesOrComments
    _ <- char ')'
    return $ EMemSize ptr

-- Function call
pFunctionCall :: Parser Expr
pFunctionCall = do
    name <- pIdentifier
    spaces
    _ <- char '('
    args <- sepBy pExpr (lexeme (char ','))
    _ <- char ')'
    return $ ECall name args

-- Integer literal
pIntLiteral :: Parser Int
pIntLiteral = read <$> pMany1 digit

-- Float literal
pFloatLiteral :: Parser Expr
pFloatLiteral = do
    intPart <- pMany1 digit
    _ <- char '.'
    fracPart <- pMany1 digit
    return $ EFloat (read (intPart ++ "." ++ fracPart))

-- Boolean literal
pBoolLiteral :: Parser Expr
pBoolLiteral =
    (string "true" >> pure (EBool True))
        <|> (string "false" >> pure (EBool False))

pChar :: Parser Expr
pChar = do
    _ <- char '\''
    c <- pCharLiteral
    _ <- char '\''
    return $ EChar c

-- Parse a character literal content, handling escape sequences
pCharLiteral :: Parser Char
pCharLiteral = do
    c <- anyChar
    if c == '\\'
        then parseEscapeChar
        else return c

-- String literal
pString :: Parser Expr
pString = do
    _ <- char '"'
    parts <- manyTill pStringSegment (char '"')
    let merged = mergeParts parts
    return $
        case merged of
            []            -> EString ""
            [SPText text] -> EString text
            _             -> EStringInterp merged

pStringSegment :: Parser StringPart
pStringSegment =
    try pInterpolatedExpr
        <|> SPText
        <$> some pStringTextChar

pStringTextChar :: Parser Char
pStringTextChar = do
    next <- lookAhead anyChar
    case next of
        '"' -> empty
        '{' -> empty
        _ -> do
            c <- anyChar
            if c == '\\'
                then parseEscapeChar
                else return c

pInterpolatedExpr :: Parser StringPart
pInterpolatedExpr = do
    _ <- char '{'
    spacesOrComments
    expr <- pExpr
    spacesOrComments
    _ <- char '}'
    return (SPExpr expr)

mergeParts :: [StringPart] -> [StringPart]
mergeParts = foldr step []
  where
    step (SPText a) (SPText b : rest) = SPText (a ++ b) : rest
    step part rest                    = part : rest

parseEscapeChar :: Parser Char
parseEscapeChar = do
    esc <- anyChar
    return $
        case esc of
            'n'  -> '\n'
            't'  -> '\t'
            '\\' -> '\\'
            '"'  -> '"'
            '\'' -> '\''
            'r'  -> '\r'
            '0'  -> '\0'
            _    -> esc

-- List literal
pList :: Parser Expr
pList = do
    _ <- char '['
    spacesOrComments
    elements <- sepBy pExpr (lexeme (char ','))
    spacesOrComments
    _ <- char ']'
    return $ EList elements

------------------------------------------------------------
-- PARAMETERS
------------------------------------------------------------

pParams :: Parser [Param]
pParams = try pNothing <|> pMultipleParams
  where
    pNothing = lexeme (string "nothing") >> pure []

pMultipleParams :: Parser [Param]
pMultipleParams = sepBy1 pParamType (lexeme (char ','))

pParamType :: Parser Param
pParamType = do
    t <- pType
    spaces
    Param t <$> pIdentifier

------------------------------------------------------------
-- TYPES & IDENTIFIERS
------------------------------------------------------------

pType :: Parser Type
pType =
    choice
        [ try (string "int") >> pure TInt
        , try (string "float") >> pure TFloat
        , try (string "bool") >> pure TBool
        , try (string "char") >> pure TChar
        , try (string "string") >> pure TString
        , try (string "pointew") >> pure TPointer
        , try pListType
        , try (string "nothing") >> pure TNothing
        ]

pListType :: Parser Type
pListType = do
    _ <- string "list"
    spaces
    innerType <- pType
    return (TList [innerType])

pIdentifier :: Parser String
pIdentifier = lexeme $ do
    first <- letter
    rest <- many (alphaNum <|> char '_')
    return (first : rest)

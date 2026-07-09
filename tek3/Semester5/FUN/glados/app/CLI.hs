{-
-- EPITECH PROJECT, 2025
-- GLaDOS
-- File description:
-- CLI - Command line interface with REPL and bytecode support
-}

module CLI (runCLI) where

import           AST                      (Function (..), Import (..))
import           Binary.Binary            (BinaryImport (..),
                                           BytecodeProgram (..), readBytecode,
                                           writeBytecode)
import           Compiler.Compiler        (compileFunctionVM, compileStmtVM)
import           Control.Monad            (unless, when)
import           Control.Monad.IO.Class   (liftIO)
import           Data.List                (intercalate, isSuffixOf)
import qualified Data.Map                 as Map
import           Linker.Linker            (linkPrograms, linkWithImports)
import           Native.Native            (ELFError (..), compileToNative)
import           Parser                   (parseWithImportsAndCallFilename)
import           System.Console.Haskeline (InputT, defaultSettings,
                                           getInputLine, outputStrLn, runInputT)
import           System.Environment       (getArgs)
import           System.Exit              (ExitCode (..), exitWith)
import           System.FilePath          (takeBaseName, (-<.>))
import           System.IO                (hIsTerminalDevice, hPrint, hPutStrLn,
                                           stderr, stdin)
import           System.IO.Error          (tryIOError)
import           Util.List                (runtimeListItems)
import           Util.String              (mkRuntimeString, runtimeContent)
import qualified UwUgrind.UwUgrind        as UwUgrind
import           Version                  (ReleaseInfo (..), loadReleaseInfo)
import           VM.Builtins              (withBuiltinsAndArgs)
import           VM.Exec                  (execWithEnv)
import           VM.Integration           (runProgram, runProgramWithArgs)
import           VM.Type                  (Environment, Instruction (..),
                                           Operator (..), RuntimeList,
                                           Value (..))

runCLI :: IO ()
runCLI = do
    args <- getArgs
    case args of
        [] -> runStdInOrRepl
        ["-h"] -> showUsage
        ["--help"] -> showUsage
        ["-v"] -> showVersion
        ["--version"] -> showVersion
        ["exec", path] -> execBytecodeFile path []
        ("exec" : path : progArgs) -> execBytecodeFile path progArgs
        ["disasm", path] -> disassembleFile path
        ["uwugrind"] -> handleUwUgrindArgs []
        (path : progArgs) | endsWith ".uwu" path -> runFileWithArgs path progArgs
        (path : progArgs) | endsWith ".gbc" path -> execBytecodeFile path progArgs
        [path] -> runFile path
        _ -> handleCommands args
  where
    endsWith suffix str = suffix `isSuffixOf` str

handleCommands :: [String] -> IO ()
handleCommands args =
    case args of
        ("compile" : rest) -> handleCompileArgs rest
        ("link" : rest) -> handleLinkArgs rest
        ("build" : rest) -> handleBuildArgs rest
        ("native" : rest) -> handleNativeArgs rest
        ("uwugrind" : rest) -> handleUwUgrindArgs rest
        _ -> do
            hPutStrLn stderr "Usage: glados [COMMAND] [OPTIONS]"
            hPutStrLn stderr "Run 'glados --help' for more information."
            exitWith (ExitFailure 84)

showVersion :: IO ()
showVersion = do
    result <- loadReleaseInfo
    case result of
        Right info -> putStrLn $ "GLaDOS v" ++ version info
        Left _     -> putStrLn "GLaDOS v1.0.2"

handleCompileArgs :: [String] -> IO ()
handleCompileArgs args =
    case parseCompileArgs args of
        Just (source, output) -> compileSingleFile source output
        Nothing -> do
            hPutStrLn stderr "Usage: glados compile <file.uwu> [-o output.owo]"
            exitWith (ExitFailure 84)

parseCompileArgs :: [String] -> Maybe (FilePath, FilePath)
parseCompileArgs [src]            = Just (src, takeBaseName src -<.> "owo")
parseCompileArgs [src, "-o", out] = Just (src, out)
parseCompileArgs _                = Nothing

handleLinkArgs :: [String] -> IO ()
handleLinkArgs args =
    case parseLinkArgs args of
        Just (owoFiles, output) -> linkOwoFiles owoFiles output
        Nothing -> do
            hPutStrLn stderr "Usage: glados link <file1.owo> <file2.owo> ... [-o output.gbc]"
            exitWith (ExitFailure 84)

parseLinkArgs :: [String] -> Maybe ([FilePath], FilePath)
parseLinkArgs args = parseLinkSourcesAndOutput args [] Nothing

parseLinkSourcesAndOutput :: [String] -> [FilePath] -> Maybe FilePath -> Maybe ([FilePath], FilePath)
parseLinkSourcesAndOutput [] [] _ = Nothing
parseLinkSourcesAndOutput [] sources Nothing = Just (reverse sources, "a.gbc")
parseLinkSourcesAndOutput [] sources (Just out) = Just (reverse sources, out)
parseLinkSourcesAndOutput ("-o" : out : rest) sources _ = parseLinkSourcesAndOutput rest sources (Just out)
parseLinkSourcesAndOutput (src : rest) sources out = parseLinkSourcesAndOutput rest (src : sources) out

handleBuildArgs :: [String] -> IO ()
handleBuildArgs args =
    case parseSourcesAndOutput args [] Nothing of
        Just (sources, output) -> buildMultiFile sources output
        Nothing -> do
            hPutStrLn stderr "Usage: glados build <file1.uwu> [file2.uwu...] [-o output.gbc]"
            exitWith (ExitFailure 84)

parseSourcesAndOutput :: [String] -> [FilePath] -> Maybe FilePath -> Maybe ([FilePath], FilePath)
parseSourcesAndOutput [] [] _ = Nothing
parseSourcesAndOutput [] sources Nothing = Just (reverse sources, defaultOutput sources)
parseSourcesAndOutput [] sources (Just out) = Just (reverse sources, out)
parseSourcesAndOutput ("-o" : out : rest) sources _ = parseSourcesAndOutput rest sources (Just out)
parseSourcesAndOutput (src : rest) sources out = parseSourcesAndOutput rest (src : sources) out

defaultOutput :: [FilePath] -> FilePath
defaultOutput []          = "a.gbc"
defaultOutput (first : _) = takeBaseName first -<.> "gbc"

handleNativeArgs :: [String] -> IO ()
handleNativeArgs args =
    case parseNativeArgs args of
        Just (sources, output) -> buildNative sources output
        Nothing -> do
            hPutStrLn stderr "Usage: glados native <file1.uwu> [file2.uwu...] [-o output]"
            exitWith (ExitFailure 84)

parseNativeArgs :: [String] -> Maybe ([FilePath], FilePath)
parseNativeArgs args = parseSourcesAndOutput args [] Nothing

buildNative :: [FilePath] -> FilePath -> IO ()
buildNative sources outPath = do
    units <- mapM compileUnit sources
    case sequence units of
        Left err -> do
            hPutStrLn stderr err
            exitWith (ExitFailure 84)
        Right compiledUnits ->
            case linkPrograms compiledUnits of
                Left linkErr -> do
                    hPrint stderr linkErr
                    exitWith (ExitFailure 84)
                Right (env, insts) -> do
                    let nativePath =
                            if ".gbc" `isSuffixOf` outPath
                                then takeBaseName outPath
                                else outPath
                    result <- compileToNative nativePath env insts
                    case result of
                        Left (AssemblyFailed err) -> do
                            hPutStrLn stderr $ "Assembly failed: " ++ err
                            exitWith (ExitFailure 84)
                        Left (LinkFailed err) -> do
                            hPutStrLn stderr $ "Linking failed: " ++ err
                            exitWith (ExitFailure 84)
                        Left (WriteError err) -> do
                            hPutStrLn stderr $ "Write error: " ++ err
                            exitWith (ExitFailure 84)
                        Right () -> do
                            putStrLn $ "Compiled " ++ show (length sources) ++ " file(s) to native binary -> " ++ nativePath
                            mapM_ (\s -> putStrLn $ "  - " ++ s) sources

showUsage :: IO ()
showUsage =
    putStrLn $
        unlines
            [ "GLaDOS - Generic Language And Data Operand Syntax"
            , ""
            , "Usage: glados [COMMAND] [OPTIONS]"
            , ""
            , "FILE TYPES:"
            , "  .uwu                            UwU source file"
            , "  .owo                            Compiled bytecode (object file)"
            , "  .gbc                            Linked binary (executable)"
            , ""
            , "COMMANDS:"
            , "  <file.uwu>                      Run a source file directly"
            , "  compile <file> [-o out.owo]     Compile a single file to bytecode"
            , "  link <files.owo...> [-o out]    Link .owo files into executable .gbc"
            , "  build <files...> [-o out]       Compile and link (shortcut)"
            , "  native <files...> [-o out]      Compile to native x86_64 binary"
            , "  exec <file.gbc|file.owo>        Execute a bytecode file"
            , "  disasm <file.gbc|file.owo>      Disassemble bytecode"
            , "  uwugrind [opts] <file.uwu>      Run with memory debugging (Valgrind-like)"
            , ""
            , "OPTIONS:"
            , "  -h, --help                      Show this help"
            , "  -v, --version                   Show version"
            , ""
            , "UWUGRIND OPTIONS:"
            , "  -v, --verbose                   Show all allocations (freed and leaked)"
            , "  -e, --show-events               Show memory events trace"
            , "  -q, --quiet                     Show only summary"
            , ""
            , "EXAMPLES:"
            , "  # Compile separately then link (like gcc)"
            , "  glados compile main.uwu -o main.owo"
            , "  glados compile lib.uwu -o lib.owo"
            , "  glados link main.owo lib.owo -o app.gbc"
            , ""
            , "  # Or compile and link in one step"
            , "  glados build main.uwu lib.uwu -o app.gbc"
            , ""
            , "  # Compile to native x86_64 executable"
            , "  glados native main.uwu -o myapp"
            , "  ./myapp"
            , ""
            , "  # Run bytecode"
            , "  glados exec app.gbc"
            , ""
            , "  # Debug memory issues with UwUgrind"
            , "  glados uwugrind myprogram.uwu"
            , "  glados uwugrind --verbose myprogram.uwu"
            , "  glados uwugrind -e myprogram.uwu"
            , ""
            , "If no command is given:"
            , "  - In a terminal: starts interactive REPL"
            , "  - Otherwise: reads from stdin"
            ]

runStdInOrRepl :: IO ()
runStdInOrRepl = do
    isTTY <- hIsTerminalDevice stdin
    if isTTY
        then runRepl
        else getContents >>= \content -> executeProgram "<stdin>" content []

runFile :: FilePath -> IO ()
runFile path = do
    contentResult <- tryIOError (readFile path)
    case contentResult of
        Left err -> do
            hPutStrLn stderr ("glados: " ++ show err)
            exitWith (ExitFailure 84)
        Right body -> executeProgram path body []

runFileWithArgs :: FilePath -> [String] -> IO ()
runFileWithArgs path progArgs = do
    contentResult <- tryIOError (readFile path)
    case contentResult of
        Left err -> do
            hPutStrLn stderr ("glados: " ++ show err)
            exitWith (ExitFailure 84)
        Right body -> executeProgram path body progArgs

executeProgram :: String -> String -> [String] -> IO ()
executeProgram filename content progArgs =
    case runProgramWithArgs filename content progArgs of
        Left (Left parseErr) -> hPrint stderr parseErr
        Left (Right execErr) -> hPutStrLn stderr execErr
        Right (outputs, result) -> do
            printRunResult outputs result

runRepl :: IO ()
runRepl = do
    putStrLn "Unusual Writting Unit REPL. Press Ctrl+D to exit. Shift+Enter for multi-line"
    runInputT defaultSettings replLoop

replLoop :: InputT IO ()
replLoop = do
    minput <- getInputLine "uwu> "
    case minput of
        Nothing -> return () -- Ctrl+D pressed
        Just line | null line -> replLoop -- Empty line, continue
        Just line -> do
            fullInput <- readUntilComplete line
            case runProgram "<repl>" fullInput of
                Left (Left parseErr) -> do
                    outputStrLn (show parseErr)
                Left (Right execErr) -> do
                    outputStrLn execErr
                Right (outputs, result) -> do
                    liftIO (printRunResult outputs result)
            replLoop

readUntilComplete :: String -> InputT IO String
readUntilComplete input = do
    minput <- getInputLine "   > "
    case minput of
        Nothing   -> return input -- Ctrl+D pressed
        Just ""   -> return input -- Empty line, complete
        Just line -> readUntilComplete (input ++ "\n" ++ line)

-- | Convert AST Import to BinaryImport for storage in .owo files
importToBinaryImport :: Import -> BinaryImport
importToBinaryImport (ImportSpecific names path) = BISpecific names path
importToBinaryImport (ImportAll path)            = BIAll path

compileSource :: String -> String -> Either String (Environment, [Instruction], [BinaryImport])
compileSource filename source =
    case parseWithImportsAndCallFilename filename source of
        Left parseErr -> Left $ "Parse error: " ++ show parseErr
        Right (imports, functions, stmts) ->
            let env = buildEnvironment functions
                compiled = concatMap compileStmtVM stmts
                binImports = map importToBinaryImport imports
             in Right (env, compiled, binImports)
  where
    buildEnvironment :: [Function] -> Environment
    buildEnvironment funcs =
        Map.fromList [(fName f, compileFunctionVM f) | f <- funcs]

compileSingleFile :: FilePath -> FilePath -> IO ()
compileSingleFile srcPath outPath = do
    contentResult <- tryIOError (readFile srcPath)
    case contentResult of
        Left err -> do
            hPutStrLn stderr $ "glados: " ++ show err
            exitWith (ExitFailure 84)
        Right content ->
            case compileSource srcPath content of
                Left err -> do
                    hPutStrLn stderr err
                    exitWith (ExitFailure 84)
                Right (env, insts, imports) -> do
                    writeBytecode outPath env insts imports
                    putStrLn $ "Compiled " ++ srcPath ++ " -> " ++ outPath
                    putStrLn $ "  Functions: " ++ show (Map.size env)
                    putStrLn $ "  Instructions: " ++ show (length insts)
                    unless (null imports) $
                        putStrLn $
                            "  Imports: " ++ show (length imports)

linkOwoFiles :: [FilePath] -> FilePath -> IO ()
linkOwoFiles owoPaths outPath = do
    programs <- mapM loadOwoFileWithImports owoPaths
    case sequence programs of
        Left err -> do
            hPutStrLn stderr err
            exitWith (ExitFailure 84)
        Right loadedPrograms ->
            case linkWithImports loadedPrograms of
                Left linkErr -> do
                    hPrint stderr linkErr
                    exitWith (ExitFailure 84)
                Right (env, insts) -> do
                    writeBytecode outPath env insts [] -- Linked binary has no pending imports
                    putStrLn $ "Linked " ++ show (length owoPaths) ++ " bytecode file(s) -> " ++ outPath
                    mapM_ (\s -> putStrLn $ "  - " ++ s) owoPaths
                    putStrLn $ "  Functions: " ++ show (Map.size env)
                    putStrLn $ "  Instructions: " ++ show (length insts)

loadOwoFileWithImports :: FilePath -> IO (Either String (FilePath, Environment, [Instruction], [BinaryImport]))
loadOwoFileWithImports path = do
    result <- readBytecode path
    case result of
        Left err -> return $ Left $ "Failed to load " ++ path ++ ": " ++ show err
        Right prog -> return $ Right (path, bcFunctions prog, bcInstructions prog, bcImports prog)

buildMultiFile :: [FilePath] -> FilePath -> IO ()
buildMultiFile sources outPath = do
    units <- mapM compileUnit sources
    case sequence units of
        Left err -> do
            hPutStrLn stderr err
            exitWith (ExitFailure 84)
        Right compiledUnits ->
            case linkPrograms compiledUnits of
                Left linkErr -> do
                    hPrint stderr linkErr
                    exitWith (ExitFailure 84)
                Right (env, insts) -> do
                    writeBytecode outPath env insts [] -- Linked binary has no pending imports
                    putStrLn $ "Built " ++ show (length sources) ++ " file(s) -> " ++ outPath
                    mapM_ (\s -> putStrLn $ "  - " ++ s) sources
                    putStrLn $ "  Functions: " ++ show (Map.size env)
                    putStrLn $ "  Instructions: " ++ show (length insts)

compileUnit :: FilePath -> IO (Either String (FilePath, Environment, [Instruction]))
compileUnit srcPath = do
    contentResult <- tryIOError (readFile srcPath)
    case contentResult of
        Left err -> return $ Left $ "glados: " ++ show err
        Right content ->
            case compileSource srcPath content of
                Left err -> return $ Left err
                Right (env, insts, _imports) -> return $ Right (srcPath, env, insts)

execBytecodeFile :: FilePath -> [String] -> IO ()
execBytecodeFile path progArgs = do
    result <- readBytecode path
    case result of
        Left err -> do
            hPutStrLn stderr $ "Failed to load bytecode: " ++ show err
            exitWith (ExitFailure 84)
        Right prog -> do
            let env = bcFunctions prog
            let insts = bcInstructions prog
            let argValues = map VString (map mkRuntimeString progArgs)
            case execWithEnv (withBuiltinsAndArgs env argValues) argValues insts [] of
                Left err' -> do
                    hPutStrLn stderr $ "Runtime error: " ++ err'
                    exitWith (ExitFailure 84)
                Right (val, _, outputs) -> printRunResult outputs val

disassembleFile :: FilePath -> IO ()
disassembleFile path = do
    result <- readBytecode path
    case result of
        Left err -> do
            hPutStrLn stderr $ "Failed to load bytecode: " ++ show err
            exitWith (ExitFailure 84)
        Right prog -> do
            putStrLn $ "; GLaDOS Bytecode Disassembly: " ++ path
            putStrLn "; ================================"
            putStrLn ""
            let funcs = Map.toList (bcFunctions prog)
            if null funcs
                then putStrLn "; No functions defined"
                else do
                    putStrLn "; Functions:"
                    mapM_ printFunction funcs
            putStrLn ""
            putStrLn "; Main program:"
            printInstructions (bcInstructions prog)

printFunction :: (String, Value) -> IO ()
printFunction (name', VFunc params body) = do
    putStrLn $ "\n.function " ++ name' ++ " (" ++ unwords params ++ ")"
    printInstructions body
printFunction (name', val) =
    putStrLn $ ".const " ++ name' ++ " = " ++ showValue val

printInstructions :: [Instruction] -> IO ()
printInstructions insts = mapM_ printInst (zip [0 ..] insts)
  where
    printInst :: (Int, Instruction) -> IO ()
    printInst (addr, inst) =
        putStrLn $ "  " ++ padLeft 4 (show addr) ++ ": " ++ showInstruction inst

padLeft :: Int -> String -> String
padLeft n s = replicate (n - length s) ' ' ++ s

showInstruction :: Instruction -> String
showInstruction (IPush val)       = "PUSH " ++ showValue val
showInstruction (IPushArg n)      = "PUSHARG " ++ show n
showInstruction (IPushVar name')  = "PUSHVAR " ++ name'
showInstruction (ISetVar name')   = "SETVAR " ++ name'
showInstruction ICall             = "CALL"
showInstruction (ICallFunc name') = "CALLFUNC " ++ name'
showInstruction IRet              = "RET"
showInstruction (IJumpIfFalse n)  = "JUMPF " ++ show n
showInstruction (IJump n)         = "JUMP " ++ show n
showInstruction IPrint            = "PRINT"
showInstruction IIndex            = "INDEX"
showInstruction (IBuildList n)    = "BUILDLIST " ++ show n
showInstruction IGetLen           = "LEN"
showInstruction IToString         = "TOSTRING"
showInstruction IMalloc           = "MALLOC"
showInstruction IFree             = "FREE"
showInstruction IMemRead          = "MEMREAD"
showInstruction IMemWrite         = "MEMWRITE"
showInstruction IMemSize          = "MEMSIZE"
showInstruction (IDebugLoc line)  = "DEBUG_LOC " ++ show line

showValue :: Value -> String
showValue (VInt n) = show n
showValue (VFloat f) = show f
showValue (VBool b) = if b then "#t" else "#f"
showValue (VChar c) = show c
showValue (VString s) = show (runtimeContent s)
showValue (VList vs) =
    let elems = map showValue (runtimeListItems vs)
     in "[" ++ intercalate ", " elems ++ "]"
showValue (VFunc ps _) = "<func(" ++ unwords ps ++ ")>"
showValue (VOp op) = showOp op
showValue (VPointer ptr) = show ptr
showValue VNothing = "nothing"

showOp :: Operator -> String
showOp OAdd       = "+"
showOp OSub       = "-"
showOp OMul       = "*"
showOp ODiv       = "/"
showOp OMod       = "%"
showOp OEq        = "=="
showOp ONotEq     = "!="
showOp OLess      = "<"
showOp OLessEq    = "<="
showOp OGreater   = ">"
showOp OGreaterEq = ">="
showOp OAnd       = "&&"
showOp OOr        = "||"
showOp ONot       = "!"

printValue :: Value -> IO ()
printValue (VInt n)    = print n
printValue (VFloat f)  = print f
printValue (VBool b)   = print b
printValue (VChar c)   = putStrLn [c]
printValue (VString s) = putStrLn (runtimeContent s)
printValue (VList vs)  = putStrLn (formatList vs)
printValue VNothing    = putStrLn "nothing"
printValue _           = putStrLn "<function>"

printRunResult :: [Value] -> Value -> IO ()
printRunResult outputs result = do
    unless (null outputs) $ do
        mapM_ (putStr . renderValueInline) outputs
        putStrLn ""
    when (null outputs || result /= VNothing) (printValue result)

renderValueInline :: Value -> String
renderValueInline (VInt n)    = show n
renderValueInline (VFloat f)  = show f
renderValueInline (VBool b)   = show b
renderValueInline (VChar c)   = [c]
renderValueInline (VString s) = runtimeContent s
renderValueInline (VList vs)  = formatList vs
renderValueInline VNothing    = "nothing"
renderValueInline _           = "<function>"

formatList :: RuntimeList -> String
formatList vs =
    "[" ++ intercalate ", " (map formatListItem (runtimeListItems vs)) ++ "]"

formatListItem :: Value -> String
formatListItem (VString s) = show (runtimeContent s)
formatListItem v           = renderValueInline v

data UwUgrindFlags = UwUgrindFlags
    { ugfVerbose    :: Bool
    , ugfShowEvents :: Bool
    , ugfQuiet      :: Bool
    }

defaultUwUgrindFlags :: UwUgrindFlags
defaultUwUgrindFlags = UwUgrindFlags False False False

parseUwUgrindFlags :: [String] -> (UwUgrindFlags, [String])
parseUwUgrindFlags = go defaultUwUgrindFlags
  where
    go flags [] = (flags, [])
    go flags ("--verbose" : rest) = go flags{ugfVerbose = True} rest
    go flags ("-v" : rest) = go flags{ugfVerbose = True} rest
    go flags ("--show-events" : rest) = go flags{ugfShowEvents = True} rest
    go flags ("-e" : rest) = go flags{ugfShowEvents = True} rest
    go flags ("--quiet" : rest) = go flags{ugfQuiet = True} rest
    go flags ("-q" : rest) = go flags{ugfQuiet = True} rest
    go flags (x : rest) =
        let (f, remaining) = go flags rest
         in (f, x : remaining)

handleUwUgrindArgs :: [String] -> IO ()
handleUwUgrindArgs args = do
    let (flags, files) = parseUwUgrindFlags args
    case files of
        [] -> do
            hPutStrLn stderr "Usage: glados uwugrind [OPTIONS] <file.uwu>"
            hPutStrLn stderr ""
            hPutStrLn stderr "OPTIONS:"
            hPutStrLn stderr "  -v, --verbose      Show all allocations (freed and leaked)"
            hPutStrLn stderr "  -e, --show-events  Show memory events trace"
            hPutStrLn stderr "  -q, --quiet        Show only summary"
            exitWith (ExitFailure 84)
        [path] -> runWithUwUgrindFileFlags path flags
        _ -> do
            hPutStrLn stderr "Usage: glados uwugrind [OPTIONS] <file.uwu>"
            exitWith (ExitFailure 84)

runWithUwUgrindFileFlags :: FilePath -> UwUgrindFlags -> IO ()
runWithUwUgrindFileFlags path flags = do
    contentResult <- tryIOError (readFile path)
    case contentResult of
        Left err -> do
            hPutStrLn stderr ("glados: " ++ show err)
            exitWith (ExitFailure 84)
        Right body ->
            case UwUgrind.runProgramWithState path body of
                Left (Left parseErr) -> hPrint stderr parseErr
                Left (Right execErr) -> hPutStrLn stderr execErr
                Right (result, state) -> do
                    unless (ugfQuiet flags || null (UwUgrind.ugOutputs result)) $ do
                        mapM_ (putStr . renderValueInline) (UwUgrind.ugOutputs result)
                        putStrLn ""
                    unless (ugfQuiet flags) $
                        case UwUgrind.ugResult result of
                            Left err  -> hPutStrLn stderr err
                            Right val -> when (val /= VNothing) (printValue val)
                    putStrLn ""
                    if ugfQuiet flags
                        then putStrLn (UwUgrind.formatReportShort (UwUgrind.ugReport result))
                        else
                            if ugfVerbose flags
                                then putStrLn (UwUgrind.formatReportVerbose state (UwUgrind.ugReport result))
                                else putStrLn (UwUgrind.formatReport (UwUgrind.ugReport result))
                    when (ugfShowEvents flags) $ do
                        putStrLn ""
                        putStrLn (UwUgrind.formatEvents state)

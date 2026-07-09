# Coding Style and Clean Code Guidelines

  

## Overview

  

GLaDOS follows strict clean code principles and Haskell best practices. We enforce code style through automated tools and maintain high code quality standards throughout the project.

  

## Forbidden Constructs

  

The following constructs are **strictly forbidden** in GLaDOS:

  

### 1. Unsafe Functions

- `unsafePerformIO` - Breaks referential transparency and type safety

- `unsafeCoerce` - Bypasses type system (except in very specific justifications)

- `unsafeInterleaveIO` - Introduces unpredictable behavior

- `unsafeDupablePerformIO` - Race conditions and unpredictability

  

### 2. Mutable State

- `IORef` - Mutable references in IO

- `MVar` - Mutable variables

- `STRef` - Mutable references in ST monad

- `writeIORef` / `modifyIORef` - Direct mutation

- Global mutable state of any kind

  

### 3. Partial Functions

- `head` / `tail` on potentially empty lists - Use pattern matching or safe alternatives

- `!!` operator - Use indexed access through safe functions

- `fromJust` - Handle Maybe explicitly

- `error` in production code - Return Either or use proper error handling

  

### 4. Side Effects

- Uncontrolled IO outside IO monad

- Global state modifications

- Implicit side effects in pure functions

  

## Why These Are Forbidden

  

| Construct | Reason |
|-----------|--------|
| **unsafe functions** | Breaks type safety guarantees and makes reasoning about code impossible |
| **Mutable state** | Makes code harder to test, reason about, and parallelize |
| **Partial functions** | Runtime crashes on edge cases; violates the "total function" principle |
| **Uncontrolled IO** | Makes code unpredictable and difficult to test |

  

## Style Enforcement

  

### Tools Used

  

1. **Fourmolu** - Code formatter for consistent formatting

2. **Stylish-Haskell** - Import and language pragma organization

  

### Running Style Checks

  

```bash

./scripts/style.sh

```

  

This script automatically:

- Finds all `.hs` files (excluding `.stack-work/`)

- Runs **Fourmolu** to format code consistently

- Runs **Stylish-Haskell** to organize imports and pragmas

- Applies all changes in-place (`-i` flag)

  

### Verbose Mode

  

For detailed output during style checking:

  

```bash

./scripts/style.sh --verbose

```

  

Shows each file being processed and exact commands executed.

  

## Configuration Files

  

### `.style/fourmolu.yaml`

Fourmolu configuration for code formatting:

- Indentation rules

- Line length limits

- Operator spacing

- Comment formatting

  

### `.style/stylish-haskell.yaml`

Stylish-Haskell configuration for imports:

- Import statement organization

- Language pragma ordering

- Module header formatting

  

## Clean Code Principles Applied

  

### 1. Immutability

- All data structures are immutable by default

- Functions operate on copies, not modifications

- State changes through environment threading (Env monad)

  

**Example**:

```haskell

-- Good:

evalProgram :: Env -> [Ast] -> [Either String (Env, Value)]


-- Bad:

modifyEnv :: IORef Env -> Ast -> IO ()

```

  

### 2. Type Safety

- Leverage Haskell's strong type system

- Use Either/Maybe for error handling (not exceptions from partial functions)

- Avoid type casts and coercions

  

**Example**:

```haskell

-- Good: Explicit error type

evalAST :: Env -> Ast -> Either String Value

  
-- Bad: Partial function that could crash

evalAST env ast = fromJust (tryEval env ast)

```

  

### 3. Pure Functions

- Separate pure computation from IO

- Keep evaluator (`evalAST`) pure

- Isolate IO in `Runners.hs`

  

**Example**:

```haskell

-- Good: evalAST is pure

evalAST :: Env -> Ast -> Either String Value

  
-- Bad: Would need to do IO in pure function

evalAST env ast = do

putStrLn "Evaluating..." -- Can't do this in pure code

```

  

### 4. No Global State

- All state threaded through function parameters

- Environment passed explicitly to all evaluator functions

- No hidden dependencies

  

### 5. Error Handling

- Use `Either String Value` for runtime errors

- Use `Maybe` for optional values

- Return meaningful error messages

  

**Example**:

```haskell

-- Good: Explicit error handling

case evalAST env expr of

Left err -> hPutStrLn stderr err

Right val -> print val

  

-- Bad: Partial function, could crash

let val = fromJust (tryEval env expr)

```

  

## Module Organization

  

Each module has a clear responsibility:

  

- **Parser.hs** - Parsing only (pure)

- **AST.hs** - AST definition and conversion (pure)

- **SExpr.hs** - S-expression data structures (pure)

- **Eval.hs** - Evaluation logic (pure)

- **Value.hs** - Runtime values (pure)

- **Env.hs** - Built-in functions and environments (pure)

- **Builtins/** - Built-in function implementations (pure)

- **Runners.hs** - IO orchestration and user interaction

- **CLI.hs** - Command-line interface

  

## Violation Consequences

  

Any use of forbidden constructs without **explicit written justification** will:

1. Trigger code review rejection

2. Block merge to main branch

3. Require refactoring before acceptance

4. Occure developper's death

  

## References

  

- [Haskell Style Guide](https://wiki.haskell.org/HaskellStyleGuide)

- [Fourmolu](https://github.com/fourmolu/fourmolu)

- [Stylish-Haskell](https://github.com/haskell/stylish-haskell)

- [Functional Programming Principles](https://en.wikipedia.org/wiki/Functional_programming)

  

## Contributing

  

Before submitting a pull request:

1. Run `./scripts/style.sh` to format code

2. Verify no unsafe functions are used

3. Ensure no mutable state is introduced

4. Write tests for new functionality
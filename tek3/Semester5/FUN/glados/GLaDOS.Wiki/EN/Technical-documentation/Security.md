# Security

  

This document describes the security aspects of the GLaDOS language, the features already implemented, and a comparative analysis with other languages.

  

---

  

## Table of contents

  

1. [Overview](#overview)
2. [Review of inspirational languages](#review-of-inspirational-languages)
3. [Implemented security features](#implemented-security-features)
4. [Limitations and potential vulnerabilities](#limitations-and-potential-vulnerabilities)
5. [Future recommendations](#future-recommendations)

  

---

  

## Overview

  

GLaDOS is a statically typed programming language that aims to provide basic protection against common programming mistakes. The language implements several security mechanisms at both runtime and compile-time.

  

Security philosophy:

- Detect and prevent common errors (division by zero, out-of-bounds access)

- Static typing to avoid type errors

- Explicit error handling with error codes

- Error isolation (clean exit with exit code 84)

  

---

  

## Review of inspirational languages

  

### C/C++ (unsafe languages)

  

Security issues:

- Buffer overflows: unchecked out-of-bounds memory access

- Use-after-free: invalid pointers

- Division by zero: undefined behavior, possible crashes

- Weak typing: dangerous implicit conversions

- No bounds checking for arrays

- Manual memory management: leaks, double free

  

Lessons for GLaDOS:

- Systematic bounds checking

- Automatic memory management (via Haskell)

- No raw pointers

- Stronger typing

  

### Python (dynamic interpreted language)

  

Strengths:

- Bounds checks for lists

- Automatic memory management

- Robust exception handling

  

Security issues:

- Dynamic typing: type errors discovered only at runtime

- Performance: runtime checks can be costly

- No integer overflow protection needed (big integers), which may hide bugs

  

Lessons for GLaDOS:

- Static typing for earlier error detection

- Runtime checks still necessary but should be controlled

  

### Rust (modern memory-safe language)

  

Strengths:

- Ownership system: prevents use-after-free and double free

- Compile-time checks: many errors caught before execution

- No raw pointers by default: memory safety guarantees

- Bounds checking with controlled panic

  

Lessons for GLaDOS:

- Strict type system

- Systematic checks where appropriate

  

### Haskell (functional language)

  

Strengths:

- Strong typing and type inference: type safety guaranteed

- Immutability by default: fewer side effects

- No raw pointers: memory safety

- Error handling with types: `Either`, `Maybe` instead of exceptions

  

Influence on GLaDOS:

- GLaDOS is implemented in Haskell and benefits from its memory safety

- Use of `Either` for error handling

- Static typing

  

---

  

## Implemented security features

  

### 1. Division-by-zero checks

  

Location: `src/VM/Exec.hs`

  

Implementation:

  

```haskell

applyOp ODiv (VInt _) (VInt 0) = Left "Runtime error: division by zero"

applyOp OMod (VInt _) (VInt 0) = Left "Runtime error: modulo by zero"

```

  

Behavior:

- Immediate detection of division or modulo by zero

- Clean program termination with an error message

- Exit code 84 (as specified)

  

Example:

```uwu

~ int result = 10 / 0

```

  

Result:

```

Runtime error: division by zero

Exit code: 84

```

  

### 2. Bounds checking

  

Location: `src/VM/Exec.hs` — `indexString`, `indexList`

  

The runtime checks indices when accessing lists and strings:

  

Lists:

- Index must be non-negative

- Index must satisfy 0 <= index < length

- Explicit error when out of bounds

  

Strings:

- Same principle as lists

- Protects against invalid memory access

  

Example:

```uwu

~ list[int] items = [1, 2, 3]

~ int value = items[10] -- out-of-bounds

```

  

Result:

```

Runtime error: index 10 out of bounds for list of length 3

Exit code: 84

```

  

### 3. Static typing

  

Location: `src/AST.hs`, `src/Parser.hs`

  

GLaDOS uses a static type system:

- Base types: `int`, `float`, `bool`, `char`, `string`, `nothing`

- Composite types: `list[Type]`

- Typed function parameters and returns

  

Advantages:

- Type errors can be detected earlier

- No dangerous implicit conversions

- Clearer code

  

Example:

```uwu

fun add int a, int b -> int

~ push a + b

nofun

```

  

The type is explicitly declared, avoiding confusion.

  

### 4. Error handling using types

  

Location: `Either String` used across the VM

  

The runtime uses Haskell's `Either` to represent errors:

  

```haskell

execWithEnv :: ... -> Either String (Value, Environment, [Value])

```

  

Advantages:

- Errors are explicit in the type

- No unchecked exceptions

- Controlled propagation of errors

  

### 5. Undefined variable checks

  

Location: `src/VM/Exec.hs` — `IPushVar`

  

The runtime verifies variable existence before use:

  

```haskell

IPushVar name ->

case Map.lookup name curEnv of

Just val -> step (idx + 1) (val : stk) curEnv outputs

Nothing -> Left $ "Runtime error: undefined variable " ++ name

```

  

Behavior:

- Explicit error when a variable is undefined

- No indeterminate values

- Protects against use of uninitialized variables

  

### 6. Function argument checks

  

Location: `src/VM/Exec.hs` — `IPushArg`

  

Checks that argument indices are valid:

  

```haskell

IPushArg i ->

if i < 0 || i >= length args

then Left $ "Runtime error: invalid argument index " ++ show i

else step (idx + 1) (args !! i : stk) curEnv outputs

```

  

Protects against:

- Access to non-existent arguments

- Negative indices

- Argument-list overflow

  

### 7. Linker validation

  

Location: `src/Linker/Linker.hs`

  

The linker validates:

- Duplicate functions: detection when a function is defined multiple times

- Required `main` function: ensure `main` exists

- Resolved imports: check that imported functions exist

  

Example link error:

```

Link error: Function 'foo' defined in both file1.owo and file2.owo

```

  

### 8. Automatic memory management

  

Advantage (indirect): GLaDOS is implemented in Haskell

  

Haskell's garbage collector provides:

- No manual memory management required

- No use-after-free (no raw pointers)

- No double free

- Memory safety guarantees

  

### 9. Type-operation validation

  

Location: `src/VM/Exec.hs` — `applyOp`

  

The runtime checks operand types for operations:

- Arithmetic: safe promotion rules (e.g., int → float)

- Logical ops: verify operands are booleans

- String ops: verify correct operand types

  

Example:

```haskell

applyOp OAnd (VBool a) (VBool b) = Right (VBool (a && b))

applyOp _ _ _ = Left "Runtime error: invalid operands for operator"

```

  

### 10. Stack checks

  

Location: `src/VM/Exec.hs`

  

The runtime verifies the stack has enough elements:

  

```haskell

ICall ->

case stack of

(op : args) -> ...

_ -> Left "Runtime error: ICall expects operator/function on stack"

```

  

Protects against:

- Stack underflow

- Calls with missing arguments

- Operations on an empty stack

  

---

  

## Limitations and potential vulnerabilities

  

### 1. No integer overflow checks

  

Issue:

- Haskell `Int` is platform-dependent (usually 64-bit signed)

- No explicit overflow detection

- Behavior can vary by platform

  

Impact:

- Risk of incorrect values for very large computations

- No automatic overflow/underflow detection

  

Recommendation:

- Add explicit checks for critical arithmetic operations

- Or use big-integer types with explicit verification

  

### 2. Static typing but no compile-time type checking

  

Issue:

- The parser accepts declared types but full type compatibility is not validated before execution

- Type errors are currently detected at runtime only

  

Example:

```uwu

fun add int a, int b -> int

~ push a + b

nofun

  

~ int result = add(true, false) -- error only detected at runtime

```

  

Recommendation:

- Implement a compile-time type checker

- Reject programs with type errors before execution

  

### 3. No protection against infinite loops

  

Issue:

- No execution time limit

- No infinite-loop detection

- Potential for DoS if running untrusted code

  

Example:

```uwu

loop if true

~ show "infinite"

noloop

```

  

Recommendation:

- Add instruction execution limits or timeouts

- Or heuristics to detect probable infinite loops

  

### 4. No sandboxing

  

Issue:

- Unrestricted filesystem or system access (via imports)

- No resource restrictions

- No isolation between programs

  

Recommendation:

- Implement a permission system

- Restrict imports to allowed paths or whitelisted modules

- Provide sandboxing for untrusted bytecode

  

### 5. Basic error handling

  

Issue:

- All errors currently stop the program (no recovery mechanism)

- No structured exception handling

- Error messages may reveal internal details

  

Recommendation:

- Implement a structured exception system

- Allow user-level error handling (try/catch)

- Improve error messages for production use

  

### 6. No deep-recursion protection

  

Issue:

- Unlimited recursion depth

- Risk of stack overflow in the Haskell runtime

- No Tail Call Optimization (TCO)

  

Recommendation:

- Implement TCO for tail-recursive calls

- Or impose recursion depth limits

- Detect runaway recursion patterns

  

### 7. Unsigned/unchecked bytecode format

  

Issue:

- Bytecode files are not cryptographically signed

- No integrity verification at load time

- Risk of executing tampered bytecode

  

Recommendation:

- Add checksums or cryptographic signatures

- Verify integrity when loading bytecode

  

---

  

## Future recommendations

  

### Short term

  

1. Compile-time type checker

- Analyze the AST before code generation

- Reject programs with type errors

  

2. Explicit overflow checks

- Add checks for critical arithmetic operations

  

3. Improved error messages

- Clearer, more informative messages with context

  

### Medium term

  

1. Structured exception system

- Language-level exceptions and try/catch

  

2. Tail Call Optimization (TCO)

- Optimize tail recursion to reduce stack usage

  

3. Sandboxing

- Isolate programs and restrict system access

  

### Long term

  

1. Formal verification

- Prove security properties where possible

  

2. Permission system

- Fine-grained access control for resources

  

3. Cryptographic signatures

- Sign and verify modules and bytecode

  

---

  

## Conclusion

  

GLaDOS implements several basic security features:

  

Strengths:

- Division-by-zero checks

- Bounds checking

- Static typing

- Automatic memory management (via Haskell)

- Linker validation

- Explicit error handling

  

Comparison with other languages:

- **Safer than C/C++**: no raw pointers, bounds checks

- **Less strict than Rust**: no ownership system, fewer compile-time guarantees

- **Similar to Python at runtime**: runtime checks, but with the advantage of static typing

  

Direction:

GLaDOS aims for a balance between safety and simplicity, providing essential runtime checks and a solid foundation for future security enhancements.